/*
 * Pokémon Stadium Recomp — Phase 6.B, Gates B1 + B2
 * SPDX-License-Identifier: MIT
 *
 * WHAT THIS IS
 *   Gate A2 proved (on console) that librt64.a can bring up a Vulkan 1.2 instance
 *   through volk + the ICD hook and that VK_EXT_headless_surface produces a
 *   surface. This probe takes the next two steps, both through RT64's OWN code:
 *
 *   B1  VkDevice through RenderInterface::createDevice()
 *       (VulkanInterface::createDevice -> VulkanDevice ctor: extension checks,
 *       descriptor indexing + scalar block layout feature chain, queue families,
 *       vkCreateDevice, vmaCreateAllocator). Nothing here re-implements it.
 *
 *   B2  The capabilities that fall out of it (RenderInterfaceCapabilities,
 *       RenderDeviceCapabilities, RenderDeviceDescription) plus RADV's memory
 *       heaps and the console's real direct-memory size, confronted against the
 *       dedicatedVideoMemory RT64 will size its texture pool from.
 *
 *   Then two real pipelines are created through the RHI — a compute pipeline
 *   with an embedded SPIR-V module (store 1 float) and a graphics pipeline with
 *   the triangle smoke test's shaders on RT64's own render pass — which is where
 *   the bindless/scalar-layout features actually have to hold.
 *
 *   No frame is drawn: creation is the thing being validated.
 *
 * WHY IT NEVER RETURNS
 *   Same discipline as Gate A2 (Phase 5.3E lesson): returning from main() in a
 *   statically linked Orbis title trips SIGSYS after the debug log is closed.
 */

#include <algorithm>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>
#include <unistd.h>

#include <orbis/libkernel.h>

// RT64's backend header: volk with VK_NO_PROTOTYPES, the RHI, and the Vulkan
// backend types (VulkanInterface / VulkanDevice / Vulkan{Shader,Pipeline}) that
// this probe uses to prove creation succeeded.
#include "vulkan/rt64_vulkan.h"

// Embedded SPIR-V: a compute module that stores 1.0f into gOut[0].
#include "shaders/store_comp_spv.h"

// The triangle smoke test's shaders (Phase 5.3C), reused verbatim.
#include "shaders/triangle_vert_spv.h"
#include "shaders/triangle_frag_spv.h"

namespace RT64 {
    // Defined in src/vulkan/rt64_vulkan.cpp; not declared in a header upstream
    // (application.cpp declares it locally too).
    extern std::unique_ptr<RenderInterface> CreateVulkanInterface();
}

// RADV's ICD entry point (libvulkan_radeon.a). volk's vkGetInstanceProcAddr is a
// pointer variable, not a function, so the hook has to be the ICD's own export —
// exactly what the bundle's vkloader forwards every thunk to.
extern "C" PFN_vkVoidFunction vk_icdGetInstanceProcAddr(VkInstance instance, const char *pName);

static void say(const char *fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf) - 2, fmt, ap);
    va_end(ap);
    strcat(buf, "\n");
    sceKernelDebugOutText(0, buf);
    fputs(buf, stdout);
    fflush(stdout);
}

[[noreturn]] static void idle(const char *why) {
    say("%s", why);
    say("GATE_B: idling; exit via PS button (never returning from main)");
    for (;;) {
        sleep(1);
    }
}

static const char *shaderFormatName(RT64::RenderShaderFormat format) {
    switch (format) {
    case RT64::RenderShaderFormat::DXIL:   return "DXIL";
    case RT64::RenderShaderFormat::SPIRV:  return "SPIRV";
    case RT64::RenderShaderFormat::METAL:  return "METAL";
    default:                               return "UNKNOWN";
    }
}

static const char *vendorName(RT64::RenderDeviceVendor vendor) {
    switch (vendor) {
    case RT64::RenderDeviceVendor::AMD:    return "AMD";
    case RT64::RenderDeviceVendor::NVIDIA: return "NVIDIA";
    case RT64::RenderDeviceVendor::INTEL:  return "INTEL";
    default:                               return "UNKNOWN";
    }
}

static const char *deviceTypeName(VkPhysicalDeviceType type) {
    switch (type) {
    case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: return "INTEGRATED_GPU";
    case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:   return "DISCRETE_GPU";
    case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:    return "VIRTUAL_GPU";
    case VK_PHYSICAL_DEVICE_TYPE_CPU:            return "CPU";
    default:                                     return "OTHER";
    }
}

// Mirrors RT64's own tables in src/vulkan/rt64_vulkan.cpp (RequiredDeviceExtensions /
// OptionalDeviceExtensions). RT64 does not expose the enabled list, so the probe
// reports presence on the physical device for exactly the names RT64 keys off.
static void reportDeviceExtensions(VkPhysicalDevice physicalDevice) {
    // RT64's RequiredDeviceExtensions.
    const char *required[] = {
        "VK_KHR_swapchain",
        "VK_EXT_scalar_block_layout",
        "VK_EXT_descriptor_indexing",
    };

    // RT64's OptionalDeviceExtensions.
    const char *optional[] = {
        "VK_KHR_acceleration_structure",
        "VK_KHR_ray_tracing_pipeline",
        "VK_KHR_pipeline_library",
        "VK_KHR_deferred_host_operations",
        "VK_EXT_sample_locations",
        "VK_EXT_load_store_op_none",
        "VK_KHR_present_id",
        "VK_KHR_present_wait",
        "VK_GOOGLE_display_timing",
        "VK_EXT_layer_settings",
    };

    uint32_t count = 0;
    vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &count, nullptr);
    std::vector<VkExtensionProperties> available(count);
    vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &count, available.data());

    auto present = [&available](const char *name) {
        for (const VkExtensionProperties &prop : available) {
            if (strcmp(prop.extensionName, name) == 0) {
                return true;
            }
        }
        return false;
    };

    uint32_t presentRequired = 0, presentOptional = 0;
    say("GATE_B1_EXT device extensions visible: %u", count);
    for (const char *name : required) {
        const bool has = present(name);
        presentRequired += has ? 1 : 0;
        say("GATE_B1_EXT   [req] %-32s %s", name, has ? "present" : "MISSING");
    }

    for (const char *name : optional) {
        const bool has = present(name);
        presentOptional += has ? 1 : 0;
        say("GATE_B1_EXT   [opt] %-32s %s", name, has ? "present" : "absent");
    }

    say("GATE_B1_EXT required %u/%u, optional %u/%u", presentRequired, uint32_t(sizeof(required) / sizeof(required[0])),
        presentOptional, uint32_t(sizeof(optional) / sizeof(optional[0])));
}

static void reportFeatureBits(VkPhysicalDevice physicalDevice) {
    VkPhysicalDeviceDescriptorIndexingFeatures indexing = {};
    indexing.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES;

    VkPhysicalDeviceScalarBlockLayoutFeatures scalarLayout = {};
    scalarLayout.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCALAR_BLOCK_LAYOUT_FEATURES;
    scalarLayout.pNext = &indexing;

    VkPhysicalDeviceFeatures2 features = {};
    features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    features.pNext = &scalarLayout;
    vkGetPhysicalDeviceFeatures2(physicalDevice, &features);

    say("GATE_B1_FEATURES_PHYS descriptorBindingPartiallyBound=%u descriptorBindingVariableDescriptorCount=%u runtimeDescriptorArray=%u scalarBlockLayout=%u",
        uint32_t(indexing.descriptorBindingPartiallyBound),
        uint32_t(indexing.descriptorBindingVariableDescriptorCount),
        uint32_t(indexing.runtimeDescriptorArray),
        uint32_t(scalarLayout.scalarBlockLayout));
}

static void reportMemoryHeaps(VkPhysicalDevice physicalDevice, const RT64::RenderDeviceDescription &desc) {
    VkPhysicalDeviceMemoryProperties memProps = {};
    vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProps);

    VkDeviceSize largestDeviceLocal = 0;
    say("GATE_B2_MEM heaps=%u types=%u", memProps.memoryHeapCount, memProps.memoryTypeCount);
    for (uint32_t i = 0; i < memProps.memoryHeapCount; i++) {
        const VkMemoryHeap &heap = memProps.memoryHeaps[i];
        const bool deviceLocal = (heap.flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) != 0;
        const bool multiInstance = (heap.flags & VK_MEMORY_HEAP_MULTI_INSTANCE_BIT) != 0;
        if (deviceLocal) {
            largestDeviceLocal = std::max(largestDeviceLocal, heap.size);
        }
        say("GATE_B2_MEM   heap[%u] %8.1f MiB (%llu bytes) flags=0x%X%s%s", i,
            double(heap.size) / (1024.0 * 1024.0), (unsigned long long)heap.size, heap.flags,
            deviceLocal ? " DEVICE_LOCAL" : "", multiInstance ? " MULTI_INSTANCE" : "");
    }

    for (uint32_t i = 0; i < memProps.memoryTypeCount; i++) {
        const VkMemoryType &type = memProps.memoryTypes[i];
        say("GATE_B2_MEM   type[%u] heap=%u flags=0x%X%s%s%s", i, type.heapIndex, type.propertyFlags,
            (type.propertyFlags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT) ? " DEVICE_LOCAL" : "",
            (type.propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) ? " HOST_VISIBLE" : "",
            (type.propertyFlags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT) ? " HOST_COHERENT" : "");
    }

    // RT64 sizes its replacement texture pool from the largest DEVICE_LOCAL heap
    // (VulkanDevice ctor -> description.dedicatedVideoMemory).
    say("GATE_B2_MEM largest DEVICE_LOCAL heap = %llu bytes (%.1f MiB)", (unsigned long long)largestDeviceLocal,
        double(largestDeviceLocal) / (1024.0 * 1024.0));
    say("GATE_B2_MEM RT64 dedicatedVideoMemory    = %llu bytes (%.1f MiB)", (unsigned long long)desc.dedicatedVideoMemory,
        double(desc.dedicatedVideoMemory) / (1024.0 * 1024.0));
    say("GATE_B2_MEM match=%s", (largestDeviceLocal == desc.dedicatedVideoMemory) ? "yes" : "NO");

    // The console's real budget. sceKernelGetDirectMemorySize() exists in this
    // SDK (orbis/libkernel.h:167); it reports the direct-memory window the title
    // may allocate GPU-visible memory from.
    const size_t directMemorySize = sceKernelGetDirectMemorySize();
    say("GATE_B2_DMEM sceKernelGetDirectMemorySize = %llu bytes (%.1f MiB)",
        (unsigned long long)directMemorySize, double(directMemorySize) / (1024.0 * 1024.0));
    if (desc.dedicatedVideoMemory > 0) {
        say("GATE_B2_DMEM dedicatedVideoMemory / direct = %.1f%%",
            100.0 * double(desc.dedicatedVideoMemory) / double(directMemorySize));
    }

    // What Application::setup() will ask TextureCache for (rt64_application.cpp):
    // max(dedicatedVideoMemory * 2 / 3, 512 MiB).
    const uint64_t minimumTexturePoolSize = 512ull * 1024ull * 1024ull;
    const uint64_t texturePoolSize = std::max((desc.dedicatedVideoMemory * 2) / 3, minimumTexturePoolSize);
    say("GATE_B2_POOL RT64 texturePoolSize would be %llu bytes (%.1f MiB)%s",
        (unsigned long long)texturePoolSize, double(texturePoolSize) / (1024.0 * 1024.0),
        (texturePoolSize == minimumTexturePoolSize) ? " [floor 512 MiB hit]" : "");
}

// Creates one compute pipeline and one graphics pipeline through the RHI. Returns
// true only if both produced a real VkPipeline.
static bool createPipelines(RT64::RenderDevice *device, RT64::RenderShaderFormat shaderFormat) {
    using namespace RT64;

    // ---------------------------------------------------------------- compute
    // Layout: one descriptor set with a read-write structured buffer at binding 0
    // (matches gOut : register(u0) in shaders/store.comp.hlsl). Creating the
    // layout exercises the descriptor-set path, bindless or not.
    RenderDescriptorSetBuilder computeSetBuilder;
    computeSetBuilder.begin();
    computeSetBuilder.addReadWriteStructuredBuffer(0);
    computeSetBuilder.end();

    RenderPipelineLayoutBuilder computeLayoutBuilder;
    computeLayoutBuilder.begin();
    computeLayoutBuilder.addDescriptorSet(computeSetBuilder);
    computeLayoutBuilder.end();

    std::unique_ptr<RenderPipelineLayout> computeLayout = computeLayoutBuilder.create(device);
    if (!computeLayout || static_cast<VulkanPipelineLayout *>(computeLayout.get())->vk == VK_NULL_HANDLE) {
        say("GATE_B2_PIPE_COMPUTE FAIL: pipeline layout");
        return false;
    }

    std::unique_ptr<RenderShader> computeShader = device->createShader(StoreCSBlobSPIRV, sizeof(StoreCSBlobSPIRV), "CSMain", shaderFormat);
    if (!computeShader || static_cast<VulkanShader *>(computeShader.get())->vk == VK_NULL_HANDLE) {
        say("GATE_B2_PIPE_COMPUTE FAIL: createShader (entry CSMain, %llu bytes)", (unsigned long long)sizeof(StoreCSBlobSPIRV));
        return false;
    }

    say("GATE_B2_PIPE_COMPUTE shader module ok (%llu bytes SPIR-V, entry CSMain)", (unsigned long long)sizeof(StoreCSBlobSPIRV));

    RenderComputePipelineDesc computeDesc(computeLayout.get(), computeShader.get(), 1, 1, 1);
    std::unique_ptr<RenderPipeline> computePipeline = device->createComputePipeline(computeDesc);
    const VkPipeline computeVk = computePipeline ? static_cast<VulkanComputePipeline *>(computePipeline.get())->vk : VK_NULL_HANDLE;
    if (computeVk == VK_NULL_HANDLE) {
        say("GATE_B2_PIPE_COMPUTE FAIL: createComputePipeline");
        return false;
    }

    say("GATE_B2_PIPE_COMPUTE ok (VkPipeline=%p)", (void *)computeVk);

    // --------------------------------------------------------------- graphics
    // Empty layout: the triangle shaders take no descriptors and no vertex
    // buffers (positions come from gl_VertexIndex). RT64 builds the VkRenderPass
    // itself from renderTargetFormat[0] (VulkanGraphicsPipeline::createRenderPass).
    RenderPipelineLayoutBuilder graphicsLayoutBuilder;
    graphicsLayoutBuilder.begin();
    graphicsLayoutBuilder.end();

    std::unique_ptr<RenderPipelineLayout> graphicsLayout = graphicsLayoutBuilder.create(device);
    if (!graphicsLayout || static_cast<VulkanPipelineLayout *>(graphicsLayout.get())->vk == VK_NULL_HANDLE) {
        say("GATE_B2_PIPE_GRAPHICS FAIL: pipeline layout");
        return false;
    }

    std::unique_ptr<RenderShader> vertexShader = device->createShader(triangle_vert_spv, sizeof(triangle_vert_spv), "main", shaderFormat);
    if (!vertexShader || static_cast<VulkanShader *>(vertexShader.get())->vk == VK_NULL_HANDLE) {
        say("GATE_B2_PIPE_GRAPHICS FAIL: createShader (vertex, entry main)");
        return false;
    }

    std::unique_ptr<RenderShader> pixelShader = device->createShader(triangle_frag_spv, sizeof(triangle_frag_spv), "main", shaderFormat);
    if (!pixelShader || static_cast<VulkanShader *>(pixelShader.get())->vk == VK_NULL_HANDLE) {
        say("GATE_B2_PIPE_GRAPHICS FAIL: createShader (pixel, entry main)");
        return false;
    }

    say("GATE_B2_PIPE_GRAPHICS shader modules ok (vert %llu B, frag %llu B)",
        (unsigned long long)sizeof(triangle_vert_spv), (unsigned long long)sizeof(triangle_frag_spv));

    RenderGraphicsPipelineDesc graphicsDesc;
    graphicsDesc.pipelineLayout = graphicsLayout.get();
    graphicsDesc.vertexShader = vertexShader.get();
    graphicsDesc.pixelShader = pixelShader.get();
    graphicsDesc.renderTargetFormat[0] = RenderFormat::B8G8R8A8_UNORM;
    graphicsDesc.renderTargetBlend[0] = RenderBlendDesc::Copy();
    graphicsDesc.renderTargetCount = 1;
    graphicsDesc.primitiveTopology = RenderPrimitiveTopology::TRIANGLE_LIST;
    graphicsDesc.cullMode = RenderCullMode::NONE;
    graphicsDesc.depthEnabled = false;
    graphicsDesc.depthWriteEnabled = false;
    graphicsDesc.depthTargetFormat = RenderFormat::UNKNOWN;

    std::unique_ptr<RenderPipeline> graphicsPipeline = device->createGraphicsPipeline(graphicsDesc);
    const VkPipeline graphicsVk = graphicsPipeline ? static_cast<VulkanGraphicsPipeline *>(graphicsPipeline.get())->vk : VK_NULL_HANDLE;
    if (graphicsVk == VK_NULL_HANDLE) {
        say("GATE_B2_PIPE_GRAPHICS FAIL: createGraphicsPipeline");
        return false;
    }

    const VkRenderPass renderPass = static_cast<VulkanGraphicsPipeline *>(graphicsPipeline.get())->renderPass;
    say("GATE_B2_PIPE_GRAPHICS ok (VkPipeline=%p, VkRenderPass=%p)", (void *)graphicsVk, (void *)renderPass);

    return true;
}

int main() {
    say("================================================================");
    say("  Pokemon Stadium PS4 — Phase 6.B: Gates B1+B2 (RT64 VkDevice)   ");
    say("  librt64.a + RADV (orbis-sdk-v1) + headless WSI               ");
    say("================================================================");

    // ============================================================= STEP 1: A2
    PFN_vkGetInstanceProcAddr loader = reinterpret_cast<PFN_vkGetInstanceProcAddr>(&vk_icdGetInstanceProcAddr);
    RT64::SetVulkanLoaderHook(loader);

    std::unique_ptr<RT64::RenderInterface> renderInterface = RT64::CreateVulkanInterface();
    if (renderInterface == nullptr) {
        idle("GATE_B1_FAIL: RT64::CreateVulkanInterface returned null");
    }

    RT64::VulkanInterface *vulkanInterface = static_cast<RT64::VulkanInterface *>(renderInterface.get());
    if (!vulkanInterface->isValid()) {
        idle("GATE_B1_FAIL: RT64 VulkanInterface is not valid");
    }

    const RT64::RenderInterfaceCapabilities &interfaceCapabilities = renderInterface->getCapabilities();
    VkInstance instance = vulkanInterface->instance;
    say("GATE_B1_INSTANCE ok (VkInstance=%p, shaderFormat=%s, RT64 apiVersion=%u.%u)",
        (void *)instance, shaderFormatName(interfaceCapabilities.shaderFormat),
        VK_VERSION_MAJOR(vulkanInterface->appInfo.apiVersion), VK_VERSION_MINOR(vulkanInterface->appInfo.apiVersion));

    VkHeadlessSurfaceCreateInfoEXT surfaceInfo = {};
    surfaceInfo.sType = VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkResult res = vkCreateHeadlessSurfaceEXT(instance, &surfaceInfo, nullptr, &surface);
    if (res != VK_SUCCESS) {
        say("GATE_B1_FAIL: vkCreateHeadlessSurfaceEXT 0x%X", (unsigned)res);
        idle("GATE_B1_FAIL: headless surface");
    }
    say("GATE_B1_SURFACE ok (VkSurfaceKHR=%p)", (void *)surface);

    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
    if (deviceCount == 0) {
        idle("GATE_B1_FAIL: no physical device");
    }
    std::vector<VkPhysicalDevice> physicalDevices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, physicalDevices.data());
    VkPhysicalDevice physicalDevice = physicalDevices[0];

    VkPhysicalDeviceProperties props = {};
    vkGetPhysicalDeviceProperties(physicalDevice, &props);
    say("GATE_B1_GPU '%s' api=%u.%u.%u type=%d (%s)", props.deviceName,
        VK_VERSION_MAJOR(props.apiVersion), VK_VERSION_MINOR(props.apiVersion), VK_VERSION_PATCH(props.apiVersion),
        (int)props.deviceType, deviceTypeName(props.deviceType));

    // Present support, as in A2: the surface has to reach a queue that can present.
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, nullptr);
    uint32_t presentFamily = UINT32_MAX;
    for (uint32_t i = 0; i < queueFamilyCount; i++) {
        VkBool32 supported = VK_FALSE;
        if ((vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevice, i, surface, &supported) == VK_SUCCESS) && supported) {
            presentFamily = i;
            break;
        }
    }
    if (presentFamily == UINT32_MAX) {
        idle("GATE_B1_FAIL: no present-capable queue family");
    }
    say("GATE_B1_SURFACE present-capable queue family %u of %u", presentFamily, queueFamilyCount);

    // ====================================================== STEP 2: B1 device
    reportDeviceExtensions(physicalDevice);
    reportFeatureBits(physicalDevice);

    // The whole point: RT64's own device creation. VulkanDevice's constructor does
    // the extension/feature checks, queue-family selection, vkCreateDevice and
    // vmaCreateAllocator. It returns nullptr when any of that fails.
    std::unique_ptr<RT64::RenderDevice> device = renderInterface->createDevice();
    if (device == nullptr) {
        idle("GATE_B1_FAIL: RT64 RenderInterface::createDevice() returned null (see stderr reasons above)");
    }

    RT64::VulkanDevice *vulkanDevice = static_cast<RT64::VulkanDevice *>(device.get());
    if (vulkanDevice->vk == VK_NULL_HANDLE) {
        idle("GATE_B1_FAIL: RT64 VulkanDevice has no VkDevice");
    }

    const RT64::RenderDeviceDescription &desc = device->getDescription();
    const RT64::RenderDeviceCapabilities &caps = device->getCapabilities();

    say("GATE_B1_DEVICE ok (VkDevice=%p)", (void *)vulkanDevice->vk);
    say("GATE_B1_DEVICE name='%s' vendor=%s(0x%04X) driverVersion=0x%016llX", desc.name.c_str(), vendorName(desc.vendor),
        unsigned(desc.vendor), (unsigned long long)desc.driverVersion);
    say("GATE_B1_DEVICE dedicatedVideoMemory=%llu bytes", (unsigned long long)desc.dedicatedVideoMemory);
    say("GATE_B1_FEATURES RT64: descriptorIndexing=%u scalarBlockLayout=%u presentWait=%u displayTiming=%u",
        uint32_t(caps.descriptorIndexing), uint32_t(caps.scalarBlockLayout), uint32_t(caps.presentWait), uint32_t(caps.displayTiming));
    say("GATE_B1_FEATURES RT64: raytracing=%u raytracingStateUpdate=%u sampleLocations=%u maxTextureSize=%llu preferHDR=%u",
        uint32_t(caps.raytracing), uint32_t(caps.raytracingStateUpdate), uint32_t(caps.sampleLocations),
        (unsigned long long)caps.maxTextureSize, uint32_t(caps.preferHDR));

    const uint32_t sampleCountsB8 = device->getSampleCountsSupported(RT64::RenderFormat::B8G8R8A8_UNORM);
    say("GATE_B1_SAMPLES B8G8R8A8_UNORM sample counts mask=0x%X", sampleCountsB8);

    if (!caps.descriptorIndexing) {
        say("GATE_B1_WARN RT64 reports descriptorIndexing=false: RT64's bindless path will be unavailable");
    }
    if (!caps.scalarBlockLayout) {
        say("GATE_B1_WARN RT64 reports scalarBlockLayout=false: required extension present but feature off");
    }

    say("GATE_B1_PASS device created by RT64");

    // ============================================== STEP 3: B2 caps and memory
    say("GATE_B2_CAPS interface.shaderFormat=%s", shaderFormatName(interfaceCapabilities.shaderFormat));
    say("GATE_B2_CAPS device.name='%s' vendor=%s driverVersion=0x%016llX dedicatedVideoMemory=%llu",
        desc.name.c_str(), vendorName(desc.vendor), (unsigned long long)desc.driverVersion,
        (unsigned long long)desc.dedicatedVideoMemory);
    say("GATE_B2_CAPS descriptorIndexing=%u scalarBlockLayout=%u sampleLocations=%u presentWait=%u displayTiming=%u raytracing=%u maxTextureSize=%llu preferHDR=%u",
        uint32_t(caps.descriptorIndexing), uint32_t(caps.scalarBlockLayout), uint32_t(caps.sampleLocations),
        uint32_t(caps.presentWait), uint32_t(caps.displayTiming), uint32_t(caps.raytracing),
        (unsigned long long)caps.maxTextureSize, uint32_t(caps.preferHDR));

    reportMemoryHeaps(physicalDevice, desc);

    // ================================================== STEP 4: real pipelines
    if (!createPipelines(device.get(), interfaceCapabilities.shaderFormat)) {
        idle("GATE_B2_FAIL: pipeline creation (see GATE_B2_PIPE_* above)");
    }

    say("GATE_B2_PASS compute + graphics pipelines created through RT64");
    idle("GATE_B2 done");
}
