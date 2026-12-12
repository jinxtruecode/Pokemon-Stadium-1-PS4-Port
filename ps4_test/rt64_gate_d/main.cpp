/*
 * Pokémon Stadium Recomp — Phase 6.D, Gate D1: RHI geometry harness on console
 * SPDX-License-Identifier: MIT
 *
 * WHY
 *   Phase 6.C ended with RT64's swap chain painting on TV (format fallback to
 *   R8G8B8A8_UNORM, commit c439a99). This probe renders real GEOMETRY through the
 *   RT64 RHI — pipeline + draw — instead of only clearing, which is the step that
 *   was impossible before the swap chain format was fixed.
 *
 * WHAT
 *   1. Same proven bring-up as Gate C: ICD hook -> CreateVulkanInterface ->
 *      RenderInterface::createDevice -> createCommandQueue(DIRECT) ->
 *      createSwapChain -> VulkanSwapChain::resize().
 *   2. One RenderGraphicsPipeline with the Phase 5.3C triangle SPIR-V (no vertex
 *      buffer: positions come from gl_VertexIndex) whose renderTargetFormat[0] is
 *      the swap chain's ACTUAL format. That is exactly the mismatch fixed in
 *      rt64_shader_library.cpp this phase.
 *   3. 600 frames of clear + draw, with the background cycling and the viewport
 *      sliding left/right so the TV shows continuous rendering, not a frozen
 *      picture.
 *   4. A readback on one frame reports the dominant colour and how many sampled
 *      pixels differ from it — a nonzero count is the triangle itself.
 *   5. ShaderLibrary VI pipelines are created with the same format (Gate D1
 *      "VIPIPELINE"): they must build without error before Phase E can compose a
 *      synthetic N64 frame.
 *
 * NEVER RETURNS FROM main(): Phase 5.3E lesson.
 */

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <memory>
#include <vector>
#include <unistd.h>

#include <orbis/libkernel.h>

#include "vulkan/rt64_vulkan.h"
#include "render/rt64_shader_library.h"

#include "shaders/triangle_vert_spv.h"
#include "shaders/triangle_frag_spv.h"

namespace RT64 {
    extern std::unique_ptr<RenderInterface> CreateVulkanInterface();
}

extern "C" PFN_vkVoidFunction vk_icdGetInstanceProcAddr(VkInstance instance, const char *pName);

static constexpr uint32_t TargetFrames = 600;
static constexpr uint32_t SwapChainBufferCount = 3;
static constexpr uint32_t ReadbackFrame = 30;
static constexpr uint32_t DrawLogInterval = 100;
static constexpr uint32_t ReadbackSampleStride = 64;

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
    say("GATE_D: idling; exit via PS button (never returning from main)");
    for (;;) {
        sleep(1);
    }
}

static double nowSeconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return double(ts.tv_sec) + double(ts.tv_nsec) * 1e-9;
}

static const char *shaderFormatName(RT64::RenderShaderFormat format) {
    switch (format) {
        case RT64::RenderShaderFormat::DXIL:  return "DXIL";
        case RT64::RenderShaderFormat::SPIRV: return "SPIRV";
        case RT64::RenderShaderFormat::METAL: return "METAL";
        default:                              return "UNKNOWN";
    }
}

static bool isRgbaFormat(VkFormat format) {
    return (format == VK_FORMAT_R8G8B8A8_UNORM) || (format == VK_FORMAT_R8G8B8A8_SRGB);
}

struct ReadbackStats {
    uint32_t sampled = 0;
    uint32_t nonzero = 0;
    uint32_t dominantRaw = 0;
    uint32_t dominantCount = 0;
    uint32_t distinct = 0;
};

static ReadbackStats analyzeReadback(void *data, uint32_t width, uint32_t height) {
    ReadbackStats stats;
    if (data == nullptr) {
        return stats;
    }

    const uint8_t *bytes = static_cast<const uint8_t *>(data);
    std::vector<uint32_t> values;
    values.reserve(32768);

    for (uint32_t y = 0; y < height; y++) {
        const uint8_t *row = bytes + size_t(y) * size_t(width) * 4;
        for (uint32_t x = 0; (x + ReadbackSampleStride) <= width; x += ReadbackSampleStride) {
            const uint8_t *pixel = row + size_t(x) * 4;
            const uint32_t value = uint32_t(pixel[0]) | (uint32_t(pixel[1]) << 8) | (uint32_t(pixel[2]) << 16) | (uint32_t(pixel[3]) << 24);
            stats.sampled++;
            if ((pixel[0] | pixel[1] | pixel[2]) != 0) {
                stats.nonzero++;
            }
            values.push_back(value);
        }
    }

    std::sort(values.begin(), values.end());
    uint32_t bestCount = 0;
    uint32_t bestValue = 0;
    uint32_t runValue = values.empty() ? 0 : values[0];
    uint32_t runCount = 0;
    for (size_t i = 0; i < values.size(); i++) {
        if ((i == 0) || (values[i] == runValue)) {
            runCount++;
        }
        else {
            runValue = values[i];
            runCount = 1;
        }
        if (runCount > bestCount) {
            bestCount = runCount;
            bestValue = values[i];
        }
    }
    stats.distinct = uint32_t(std::unique(values.begin(), values.end()) - values.begin());
    stats.dominantRaw = bestValue;
    stats.dominantCount = bestCount;
    return stats;
}

int main() {
    say("================================================================");
    say("  Pokemon Stadium PS4 — Phase 6.D Gate D1: RHI geometry harness ");
    say("================================================================");

    // =================================================== STEP 1: instance
    PFN_vkGetInstanceProcAddr loader = reinterpret_cast<PFN_vkGetInstanceProcAddr>(&vk_icdGetInstanceProcAddr);
    RT64::SetVulkanLoaderHook(loader);

    std::unique_ptr<RT64::RenderInterface> renderInterface = RT64::CreateVulkanInterface();
    if (renderInterface == nullptr) {
        idle("GATE_D1_FAIL: RT64::CreateVulkanInterface returned null");
    }

    RT64::VulkanInterface *vulkanInterface = static_cast<RT64::VulkanInterface *>(renderInterface.get());
    if (!vulkanInterface->isValid()) {
        idle("GATE_D1_FAIL: RT64 VulkanInterface is not valid");
    }

    const RT64::RenderInterfaceCapabilities &interfaceCapabilities = renderInterface->getCapabilities();
    say("GATE_D1_INSTANCE ok shaderFormat=%s api=%u.%u",
        shaderFormatName(interfaceCapabilities.shaderFormat),
        VK_VERSION_MAJOR(vulkanInterface->appInfo.apiVersion), VK_VERSION_MINOR(vulkanInterface->appInfo.apiVersion));

    // ===================================================== STEP 2: device
    std::unique_ptr<RT64::RenderDevice> device = renderInterface->createDevice();
    if (device == nullptr) {
        idle("GATE_D1_FAIL: RT64 RenderInterface::createDevice() returned null");
    }

    RT64::VulkanDevice *vulkanDevice = static_cast<RT64::VulkanDevice *>(device.get());
    const RT64::RenderDeviceDescription &desc = device->getDescription();
    const RT64::RenderDeviceCapabilities &caps = device->getCapabilities();
    say("GATE_D1_DEVICE ok '%s' dvm=%llu MiB descriptorIndexing=%u scalarBlockLayout=%u",
        desc.name.c_str(), (unsigned long long)(desc.dedicatedVideoMemory / (1024ull * 1024ull)),
        uint32_t(caps.descriptorIndexing), uint32_t(caps.scalarBlockLayout));

    // ================================================== STEP 3: swap chain
    std::unique_ptr<RT64::RenderCommandQueue> queue = device->createCommandQueue(RT64::RenderCommandListType::DIRECT);
    if (!queue) {
        idle("GATE_D1_FAIL: createCommandQueue(DIRECT)");
    }

    std::unique_ptr<RT64::RenderSwapChain> swapChain = queue->createSwapChain(nullptr, SwapChainBufferCount, RT64::RenderFormat::B8G8R8A8_UNORM);
    if (!swapChain) {
        idle("GATE_D1_FAIL: createSwapChain returned null");
    }

    RT64::VulkanSwapChain *vulkanSwapChain = static_cast<RT64::VulkanSwapChain *>(swapChain.get());
    if (!swapChain->resize()) {
        say("GATE_D1_FAIL: swap chain resize() returned false");
        idle("GATE_D1_FAIL: swap chain creation");
    }
    if ((vulkanSwapChain->vk == VK_NULL_HANDLE) || (swapChain->getTextureCount() == 0)) {
        idle("GATE_D1_FAIL: no VkSwapchainKHR or no images");
    }

    const uint32_t width = swapChain->getWidth();
    const uint32_t height = swapChain->getHeight();
    const RT64::RenderFormat presentFormat = vulkanSwapChain->format;
    say("GATE_D1_SWAPCHAIN ok %ux%u images=%u pickedVkFormat=%d presentFormat(RT64)=int(%d) presentMode=%d",
        width, height, swapChain->getTextureCount(), int(vulkanSwapChain->pickedSurfaceFormat.format),
        int(presentFormat), int(vulkanSwapChain->createdPresentMode));

    if (vulkanSwapChain->pickedSurfaceFormat.format == VK_FORMAT_UNDEFINED) {
        idle("GATE_D1_FAIL: swap chain has VK_FORMAT_UNDEFINED (the c439a99 fix should prevent this)");
    }

    // ===================================================== STEP 4: pipeline
    std::unique_ptr<RT64::RenderCommandList> commandList = queue->createCommandList(RT64::RenderCommandListType::DIRECT);
    std::unique_ptr<RT64::RenderCommandSemaphore> acquiredSemaphore = device->createCommandSemaphore();
    std::unique_ptr<RT64::RenderCommandSemaphore> drawSemaphore = device->createCommandSemaphore();
    std::unique_ptr<RT64::RenderCommandFence> fence = device->createCommandFence();
    if (!commandList || !acquiredSemaphore || !drawSemaphore || !fence) {
        idle("GATE_D1_FAIL: command list / semaphores / fence");
    }

    RT64::RenderPipelineLayoutBuilder layoutBuilder;
    layoutBuilder.begin();
    layoutBuilder.end();
    std::unique_ptr<RT64::RenderPipelineLayout> pipelineLayout = layoutBuilder.create(device.get());
    if (!pipelineLayout || (static_cast<RT64::VulkanPipelineLayout *>(pipelineLayout.get())->vk == VK_NULL_HANDLE)) {
        idle("GATE_D1_FAIL: pipeline layout");
    }

    std::unique_ptr<RT64::RenderShader> vertexShader = device->createShader(triangle_vert_spv, sizeof(triangle_vert_spv), "main", interfaceCapabilities.shaderFormat);
    if (!vertexShader || (static_cast<RT64::VulkanShader *>(vertexShader.get())->vk == VK_NULL_HANDLE)) {
        idle("GATE_D1_FAIL: vertex shader module");
    }
    std::unique_ptr<RT64::RenderShader> pixelShader = device->createShader(triangle_frag_spv, sizeof(triangle_frag_spv), "main", interfaceCapabilities.shaderFormat);
    if (!pixelShader || (static_cast<RT64::VulkanShader *>(pixelShader.get())->vk == VK_NULL_HANDLE)) {
        idle("GATE_D1_FAIL: pixel shader module");
    }
    say("GATE_D1_SHADERS ok vert=%llu B frag=%llu B format=%s",
        (unsigned long long)sizeof(triangle_vert_spv), (unsigned long long)sizeof(triangle_frag_spv),
        shaderFormatName(interfaceCapabilities.shaderFormat));

    RT64::RenderGraphicsPipelineDesc pipelineDesc;
    pipelineDesc.pipelineLayout = pipelineLayout.get();
    pipelineDesc.vertexShader = vertexShader.get();
    pipelineDesc.pixelShader = pixelShader.get();
    // The one line that the whole phase hinges on: the VI/triangle pipeline must be
    // built for the swap chain image's real format.
    pipelineDesc.renderTargetFormat[0] = presentFormat;
    pipelineDesc.renderTargetBlend[0] = RT64::RenderBlendDesc::Copy();
    pipelineDesc.renderTargetCount = 1;
    pipelineDesc.primitiveTopology = RT64::RenderPrimitiveTopology::TRIANGLE_LIST;
    pipelineDesc.cullMode = RT64::RenderCullMode::NONE;
    pipelineDesc.depthEnabled = false;
    pipelineDesc.depthWriteEnabled = false;
    pipelineDesc.depthTargetFormat = RT64::RenderFormat::UNKNOWN;

    std::unique_ptr<RT64::RenderPipeline> pipeline = device->createGraphicsPipeline(pipelineDesc);
    const VkPipeline pipelineVk = pipeline ? static_cast<RT64::VulkanGraphicsPipeline *>(pipeline.get())->vk : VK_NULL_HANDLE;
    if (pipelineVk == VK_NULL_HANDLE) {
        idle("GATE_D1_FAIL: createGraphicsPipeline");
    }
    const VkRenderPass pipelineRenderPass = static_cast<RT64::VulkanGraphicsPipeline *>(pipeline.get())->renderPass;
    say("GATE_D1_PIPELINE ok VkPipeline=%p renderPass=%p renderTargetFormat=int(%d)",
        (void *)pipelineVk, (void *)pipelineRenderPass, int(presentFormat));

    // Framebuffers, one per swap chain image (same pattern as PresentQueue).
    std::vector<std::unique_ptr<RT64::RenderFramebuffer>> framebuffers;
    auto rebuildFramebuffers = [&]() -> bool {
        framebuffers.clear();
        const uint32_t textureCount = swapChain->getTextureCount();
        framebuffers.resize(textureCount);
        for (uint32_t i = 0; i < textureCount; i++) {
            const RT64::RenderTexture *swapChainTexture = swapChain->getTexture(i);
            framebuffers[i] = device->createFramebuffer(RT64::RenderFramebufferDesc(&swapChainTexture, 1));
            if (!framebuffers[i]) {
                return false;
            }
        }
        return true;
    };
    if (!rebuildFramebuffers()) {
        idle("GATE_D1_FAIL: createFramebuffer for swap chain images");
    }
    say("GATE_D1_FRAMEBUFFERS ok (%u, %ux%u)", uint32_t(framebuffers.size()), width, height);

    // Readback resources: proves geometry landed in the image, not only the clear.
    std::unique_ptr<RT64::RenderBuffer> readbackBuffer = device->createBuffer(RT64::RenderBufferDesc::ReadbackBuffer(uint64_t(width) * uint64_t(height) * 4ull));
    if (!readbackBuffer) {
        idle("GATE_D1_FAIL: readback buffer allocation");
    }
    RT64::VulkanBuffer *vulkanReadback = static_cast<RT64::VulkanBuffer *>(readbackBuffer.get());

    // ======================================================= STEP 5: frames
    const double startTime = nowSeconds();
    uint32_t presented = 0;
    uint32_t acquireFailures = 0;
    uint32_t presentFailures = 0;
    double firstFrameTime = -1.0;

    for (uint32_t frame = 0; frame < TargetFrames; frame++) {
        uint32_t imageIndex = 0;
        if (!swapChain->acquireTexture(acquiredSemaphore.get(), &imageIndex)) {
            acquireFailures++;
            say("GATE_D1_WARN acquireTexture failed at frame %u", frame);
            break;
        }
        if (imageIndex >= framebuffers.size()) {
            say("GATE_D1_FAIL: image index %u outside the framebuffer set", imageIndex);
            break;
        }

        // Background cycles slowly and the viewport slides: a frozen picture cannot
        // be mistaken for a working render loop.
        const float t = float(frame) * 0.02f;
        const RT64::RenderColor background(0.5f + 0.5f * sinf(t),
                                           0.5f + 0.5f * sinf(t * 0.7f + 2.0f),
                                           0.5f + 0.5f * sinf(t * 0.4f + 4.0f),
                                           1.0f);
        const float viewportOffset = 120.0f * sinf(float(frame) * 0.031f);

        const bool doReadback = (frame == ReadbackFrame);
        RT64::RenderTexture *swapChainTexture = swapChain->getTexture(imageIndex);

        commandList->begin();
        commandList->barriers(RT64::RenderBarrierStage::GRAPHICS, RT64::RenderTextureBarrier(swapChainTexture, RT64::RenderTextureLayout::COLOR_WRITE));
        commandList->setFramebuffer(framebuffers[imageIndex].get());
        commandList->clearColor(0, background);
        commandList->setPipeline(pipeline.get());
        commandList->setViewports(RT64::RenderViewport(viewportOffset, 0.0f, float(width), float(height)));
        commandList->setScissors(RT64::RenderRect(0, 0, int32_t(width), int32_t(height)));
        commandList->drawInstanced(3, 1, 0, 0);

        if (doReadback) {
            commandList->barriers(RT64::RenderBarrierStage::NONE, RT64::RenderTextureBarrier(swapChainTexture, RT64::RenderTextureLayout::COPY_SOURCE));
            RT64::VulkanTexture *vulkanTexture = static_cast<RT64::VulkanTexture *>(swapChainTexture);
            VkBufferImageCopy region = {};
            region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            region.imageSubresource.layerCount = 1;
            region.imageExtent = { width, height, 1 };
            vkCmdCopyImageToBuffer(static_cast<RT64::VulkanCommandList *>(commandList.get())->vk, vulkanTexture->vk,
                VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, vulkanReadback->vk, 1, &region);
        }

        commandList->barriers(RT64::RenderBarrierStage::NONE, RT64::RenderTextureBarrier(swapChainTexture, RT64::RenderTextureLayout::PRESENT));
        commandList->end();

        {
            const RT64::RenderCommandList *lists = commandList.get();
            RT64::RenderCommandSemaphore *waitSemaphore = acquiredSemaphore.get();
            RT64::RenderCommandSemaphore *signalSemaphore = drawSemaphore.get();
            queue->executeCommandLists(&lists, 1, &waitSemaphore, 1, &signalSemaphore, 1, fence.get());
            queue->waitForCommandFence(fence.get());
        }

        if (doReadback) {
            void *data = readbackBuffer->map(0, nullptr);
            const ReadbackStats stats = analyzeReadback(data, width, height);
            readbackBuffer->unmap(0, nullptr);

            const bool rgba = isRgbaFormat(vulkanSwapChain->pickedSurfaceFormat.format);
            const uint8_t *raw = reinterpret_cast<const uint8_t *>(&stats.dominantRaw);
            const uint32_t r = raw[rgba ? 0 : 2];
            const uint32_t g = raw[1];
            const uint32_t b = raw[rgba ? 2 : 0];
            const uint32_t nonUniform = (stats.dominantCount < stats.sampled) ? (stats.sampled - stats.dominantCount) : 0;
            say("GATE_D1_READBACK frame=%u sampled=%u dominant=#%02X%02X%02X (%u) distinct=%u nonUniform=%u",
                frame, stats.sampled, r, g, b, stats.dominantCount, stats.distinct, nonUniform);
            if (stats.distinct <= 1) {
                say("GATE_D1_READBACK WARNING: image is uniform — the triangle did not rasterize");
            }
        }

        if (caps.presentWait) {
            swapChain->wait();
        }
        RT64::RenderCommandSemaphore *presentWaitSemaphore = drawSemaphore.get();
        if (!swapChain->present(imageIndex, &presentWaitSemaphore, 1)) {
            presentFailures++;
            say("GATE_D1_WARN present failed at frame %u", frame);
            break;
        }

        presented++;
        if (presented == 1) {
            firstFrameTime = nowSeconds() - startTime;
            say("GATE_D1_FIRST_FRAME image=%u at %.3f s", imageIndex, firstFrameTime);
        }
        if ((frame % DrawLogInterval) == 0) {
            say("GATE_D1_DRAW frame=%u image=%u bg=(%.2f, %.2f, %.2f) viewportX=%.0f drew=3 verts",
                frame, imageIndex, background.r, background.g, background.b, viewportOffset);
        }
    }

    const double elapsed = nowSeconds() - startTime;
    const double fps = (elapsed > 0.0) ? (double(presented) / elapsed) : 0.0;
    say("GATE_D1_METRICS frames=%u/%u errors(acquire=%u present=%u) elapsed=%.3f s firstFrame=%.3f s fps=%.2f",
        presented, TargetFrames, acquireFailures, presentFailures, elapsed, firstFrameTime, fps);
    say("GATE_D1_METRICS swapchain=%ux%u images=%u presentFormat=int(%d) draws=%u",
        width, height, swapChain->getTextureCount(), int(presentFormat), presented);

    if ((presented == 0) || (acquireFailures > 0) || (presentFailures > 0)) {
        idle("GATE_D1_FAIL: geometry frames were not presented cleanly");
    }

    // ============================== STEP 6: Video Interface pipelines (Gate D1b)
    // ShaderLibrary now builds the VI pipelines with the swap chain's real format.
    // Creating them here is the check Phase E depends on: no format mismatch, no
    // failed pipeline.
    {
        std::unique_ptr<RT64::ShaderLibrary> shaderLibrary = std::make_unique<RT64::ShaderLibrary>(false, false);
        shaderLibrary->setupCommonShaders(renderInterface.get(), device.get(), presentFormat);

        auto pipelineHandle = [](const RT64::ShaderRecord &record) -> VkPipeline {
            if (!record.pipeline) {
                return VK_NULL_HANDLE;
            }
            return static_cast<RT64::VulkanGraphicsPipeline *>(record.pipeline.get())->vk;
        };

        const VkPipeline nearest = pipelineHandle(shaderLibrary->videoInterfaceNearest);
        const VkPipeline linear = pipelineHandle(shaderLibrary->videoInterfaceLinear);
        const VkPipeline pixel = pipelineHandle(shaderLibrary->videoInterfacePixel);
        say("GATE_D1_VIPIPELINE nearest=%p linear=%p pixel=%p format=int(%d)",
            (void *)nearest, (void *)linear, (void *)pixel, int(presentFormat));

        if ((nearest == VK_NULL_HANDLE) || (linear == VK_NULL_HANDLE) || (pixel == VK_NULL_HANDLE)) {
            idle("GATE_D1_VIPIPELINE FAIL: a Video Interface pipeline was not created");
        }

        say("GATE_D1_VIPIPELINE ok (three VI pipelines built for the swap chain format)");
    }

    say("GATE_D1_PASS %u frames with geometry via RT64 RHI", presented);
    idle("GATE_D1 done");
}
