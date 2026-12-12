/*
 * Pokémon Stadium Recomp — Phase 6.A, Gate A2 probe
 * SPDX-License-Identifier: MIT
 *
 * WHAT THIS IS
 *   The smallest program that can only work if everything Gate A2 claims is true:
 *
 *     1. librt64.a (built for Orbis) brings up volk through a CALLER-SUPPLIED
 *        loader instead of dlopen() — the __ORBIS__ path added in Phase 6.A
 *        (RT64::SetVulkanLoaderHook).
 *     2. That loader is RADV's own vk_icdGetInstanceProcAddr, statically linked
 *        from the orbis-sdk-v1 bundle (libvulkan_radeon.a). There is no Vulkan
 *        loader on this console.
 *     3. The instance RT64 creates requests exactly the extensions RT64 now
 *        requires on Orbis (VK_KHR_surface + VK_EXT_headless_surface), with
 *        API 1.2 — the same VkApplicationInfo the real backend uses.
 *     4. VK_EXT_headless_surface actually produces a VkSurfaceKHR, and RADV
 *        reports a physical device plus surface capabilities through it.
 *
 *   No VkDevice is created and no swap chain is built: that is Gate A3's job
 *   (RenderShare/render targets), and it needs the full RT64 device path.
 *
 * WHY IT NEVER RETURNS
 *   Lesson from Phase 5.3E / hello_world: returning from main() in a statically
 *   linked Orbis title trips SIGSYS after the debug log is already closed, which
 *   reads like a crash in whatever ran last. The probe parks in a passive loop so
 *   the log stays complete and the title stays alive for the console's debugger.
 */

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <unistd.h>

#include <orbis/libkernel.h>

// RT64's backend header. It pulls volk in with VK_NO_PROTOTYPES, so every Vulkan
// entry point below is volk's function pointer — the same ones librt64.a fills in
// — and the compile happens against the exact headers librt64.a was built with.
#include "vulkan/rt64_vulkan.h"

namespace RT64 {
    // Defined in src/vulkan/rt64_vulkan.cpp. Not declared in a header upstream
    // (application.cpp declares it locally), so the probe does the same.
    extern std::unique_ptr<RenderInterface> CreateVulkanInterface();
}

// RADV's ICD entry point, exported by libvulkan_radeon.a. The bundle's vkloader
// forwards every vk* thunk through this same function; the probe uses it directly
// because volk's vkGetInstanceProcAddr is a pointer (NULL until initialised), not
// a function to take the address of.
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
    say("GATE_A2: idling; exit via PS button (never returning from main)");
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

int main() {
    say("================================================================");
    say("  Pokemon Stadium PS4 — Phase 6.A Gate A2: RT64 static lib probe");
    say("  Stack: librt64.a (Orbis) + RADV (orbis-sdk-v1) + headless WSI  ");
    say("================================================================");

    // ---------------------------------------------------------------- 1. loader
    PFN_vkGetInstanceProcAddr loader = reinterpret_cast<PFN_vkGetInstanceProcAddr>(&vk_icdGetInstanceProcAddr);
    RT64::SetVulkanLoaderHook(loader);
    say("GATE_A2 hook installed (vk_icdGetInstanceProcAddr)");

    // ------------------------------------------------- 2. RT64 instance via volk
    // CreateVulkanInterface() is the unmodified RT64 entry point: it calls
    // volkInitializeCustom(hook), checks RequiredInstanceExtensions (which now
    // includes VK_EXT_headless_surface on Orbis) and creates a Vulkan 1.2 instance.
    std::unique_ptr<RT64::RenderInterface> renderInterface = RT64::CreateVulkanInterface();
    if (renderInterface == nullptr) {
        idle("GATE_A2 FAIL: RT64::CreateVulkanInterface returned null (volk custom path)");
    }
    RT64::VulkanInterface *vulkanInterface = static_cast<RT64::VulkanInterface *>(renderInterface.get());
    if (!vulkanInterface->isValid()) {
        idle("GATE_A2 FAIL: RT64 VulkanInterface is not valid");
    }
    say("GATE_A2 volk ok");
    say("GATE_A2 vkCreateInstance ok (RT64 VulkanInterface valid)");

    VkInstance instance = vulkanInterface->instance;
    say("GATE_A2 RT64 capabilities: shaderFormat=%s", shaderFormatName(vulkanInterface->getCapabilities().shaderFormat));
    say("GATE_A2 VkInstance=%p (volkLoadInstance already applied by RT64)", (void *)instance);

    // ------------------------------------------------------- 3. headless surface
    VkHeadlessSurfaceCreateInfoEXT surfaceInfo = {};
    surfaceInfo.sType = VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkResult res = vkCreateHeadlessSurfaceEXT(instance, &surfaceInfo, nullptr, &surface);
    if (res != VK_SUCCESS) {
        say("GATE_A2 FAIL: vkCreateHeadlessSurfaceEXT returned 0x%X", (unsigned)res);
        idle("GATE_A2 FAIL: headless surface");
    }
    say("GATE_A2 vkCreateHeadlessSurfaceEXT ok (VkSurfaceKHR=%p)", (void *)surface);

    // ------------------------------------------------------- 4. physical devices
    uint32_t deviceCount = 0;
    res = vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
    if ((res != VK_SUCCESS) || (deviceCount == 0)) {
        say("GATE_A2 FAIL: vkEnumeratePhysicalDevices count=%u res=0x%X", deviceCount, (unsigned)res);
        idle("GATE_A2 FAIL: no physical device");
    }
    say("GATE_A2 vkEnumeratePhysicalDevices: %u device(s)", deviceCount);

    VkPhysicalDevice devices[4] = {};
    if (deviceCount > 4) {
        deviceCount = 4;
    }
    res = vkEnumeratePhysicalDevices(instance, &deviceCount, devices);
    if (res != VK_SUCCESS) {
        idle("GATE_A2 FAIL: vkEnumeratePhysicalDevices list");
    }

    VkPhysicalDevice physicalDevice = devices[0];
    VkPhysicalDeviceProperties props = {};
    vkGetPhysicalDeviceProperties(physicalDevice, &props);
    say("GATE_A2 GPU: '%s' api=%u.%u.%u driver=0x%08X type=%d",
        props.deviceName,
        VK_VERSION_MAJOR(props.apiVersion), VK_VERSION_MINOR(props.apiVersion), VK_VERSION_PATCH(props.apiVersion),
        props.driverVersion, (int)props.deviceType);

    // ------------------------------------------------------ 5. surface plumbing
    VkSurfaceCapabilitiesKHR caps = {};
    res = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface, &caps);
    if (res != VK_SUCCESS) {
        say("GATE_A2 FAIL: vkGetPhysicalDeviceSurfaceCapabilitiesKHR 0x%X", (unsigned)res);
        idle("GATE_A2 FAIL: surface capabilities");
    }
    say("GATE_A2 surface caps: %ux%u (min %u max %u images), usage=0x%X",
        caps.currentExtent.width, caps.currentExtent.height,
        caps.minImageCount, caps.maxImageCount, (unsigned)caps.supportedUsageFlags);

    uint32_t formatCount = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount, nullptr);
    say("GATE_A2 surface formats: %u", formatCount);

    uint32_t presentModeCount = 0;
    vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface, &presentModeCount, nullptr);
    say("GATE_A2 present modes: %u", presentModeCount);

    // The queue family RT64 will use is the first one that can present.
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
        idle("GATE_A2 FAIL: no queue family supports present on the headless surface");
    }
    say("GATE_A2 present-capable queue family: %u of %u", presentFamily, queueFamilyCount);

    say("GATE_A2 PASS: RT64 instance + headless surface + physical device + present path");
    idle("GATE_A2 done");
}
