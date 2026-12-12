/*
 * Pokémon Stadium Recomp — Phase 6.C-diag round 2
 * SPDX-License-Identifier: MIT
 *
 * WHERE WE ARE
 *   Round 1 on console: RT64's swap chain path ran 300/300 frames with 0 errors,
 *   60.8 fps, TV black — and the readback of the image the RT64 path had just
 *   cleared was 32400/32400 pixels #000000. The ALT segment (triangle-style
 *   acquire/submit/present on the same VkSwapchainKHR) also stayed black on TV
 *   and reported 120/120 frames with no errors.
 *
 * WHAT THIS ROUND ASKS, AND HOW IT ASKS IT
 *   H1  the command buffer never executes on the GPU (fence returns, contents
 *       never change)
 *       -> readback the same host buffer twice, ~1 s apart, without rendering in
 *          between; if the contents change, something is writing asynchronously.
 *       -> log the queue family/index/handle each path uses, plus a raw
 *          vkQueueWaitIdle result, and present the raw paths through a queue
 *          obtained by hand with vkGetDeviceQueue(device, 0, 0, &q).
 *
 *   H2  RT64's VkSwapchainCreateInfoKHR differs from the triangle's in a way that
 *       breaks the wsi_orbis flip
 *       -> bisection on RT64's own surface: create a swap chain with the
 *          triangle's exact parameters (+TRANSFER_SRC twin for the readback),
 *          then one with RT64's own createInfo, then (if only one field differs)
 *          one that isolates that field. Print every field of both sets first —
 *          the textual diff is half the answer. Green / red / magenta on TV.
 *
 *   H3  the clear itself does not land in the image
 *       -> every raw segment copies the image to a host buffer right after the
 *          clear and reports the dominant pixel.
 *
 *   Colours: white = RT64 path and ALT (round 1 signature), green = triangle
 *   params, red = RT64 params, magenta = isolated-field variant.
 *
 * Layouts used by the raw segments (ALT + bisection):
 *   barrier UNDEFINED -> GENERAL, vkCmdClearColorImage(GENERAL),
 *   vkCmdCopyImageToBuffer(GENERAL), barrier GENERAL -> PRESENT_SRC.
 *   GENERAL is one of the two layouts vkCmdClearColorImage accepts and one of the
 *   layouts vkCmdCopyImageToBuffer accepts, so clear and copy need no layout
 *   change between them. (The round-1 hint suggested copying from TRANSFER_DST;
 *   that is invalid — vkCmdCopyImageToBuffer requires TRANSFER_SRC_OPTIMAL or
 *   GENERAL.)
 *
 * NEVER RETURNS FROM main(): Phase 5.3E lesson.
 */

#include <algorithm>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <memory>
#include <unordered_map>
#include <vector>
#include <unistd.h>

#include <orbis/libkernel.h>

#include "vulkan/rt64_vulkan.h"

namespace RT64 {
    extern std::unique_ptr<RenderInterface> CreateVulkanInterface();
}

extern "C" PFN_vkVoidFunction vk_icdGetInstanceProcAddr(VkInstance instance, const char *pName);

static constexpr uint32_t TargetFrames = 300;
static constexpr uint32_t AltFrames = 120;
static constexpr uint32_t BisectFrames = 90;
static constexpr uint32_t SwapChainBufferCount = 3;
static constexpr uint32_t ReadbackFrameA = 10;
static constexpr uint32_t ReadbackFrameB = 250;
static constexpr uint32_t AltReadbackFrame = 60;
static constexpr uint32_t BisectReadbackFrame = 45;
static constexpr uint32_t ReadbackSampleStride = 64;

static const RT64::RenderColor SignatureWhite(1.0f, 1.0f, 1.0f, 1.0f);
static const RT64::RenderColor SignatureGreen(0.0f, 1.0f, 0.0f, 1.0f);   // triangle params (exact)
static const RT64::RenderColor SignatureYellow(1.0f, 1.0f, 0.0f, 1.0f);  // triangle params + TRANSFER_SRC
static const RT64::RenderColor SignatureRed(1.0f, 0.0f, 0.0f, 1.0f);     // RT64 params
static const RT64::RenderColor SignatureMagenta(1.0f, 0.0f, 1.0f, 1.0f); // isolated field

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
    say("GATE_C: idling; exit via PS button (never returning from main)");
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

static const char *vkResultName(VkResult result) {
    switch (result) {
        case VK_SUCCESS:                        return "VK_SUCCESS";
        case VK_SUBOPTIMAL_KHR:                 return "VK_SUBOPTIMAL_KHR";
        case VK_ERROR_OUT_OF_DATE_KHR:          return "VK_ERROR_OUT_OF_DATE_KHR";
        case VK_ERROR_SURFACE_LOST_KHR:         return "VK_ERROR_SURFACE_LOST_KHR";
        case VK_ERROR_DEVICE_LOST:              return "VK_ERROR_DEVICE_LOST";
        case VK_TIMEOUT:                        return "VK_TIMEOUT";
        default:                                return "OTHER";
    }
}

// ------------------------------------------------------------------ readback

struct ReadbackStats {
    uint32_t sampled = 0;
    uint32_t nonzero = 0;
    uint32_t dominantBGR = 0;
    uint32_t dominantCount = 0;
    uint32_t distinct = 0;
    uint32_t black = 0;   // pixels whose RGB is exactly (0,0,0)
};

// B8G8R8A8_UNORM memory order: byte 0 = B, 1 = G, 2 = R, 3 = A.
// R8G8B8A8_UNORM (what the Orbis WSI offers) has R in byte 0 and B in byte 2, so
// the decode has to follow the swap chain's real format or red reads as blue.
static ReadbackStats analyzeReadback(void *data, uint32_t width, uint32_t height) {
    ReadbackStats stats;
    if (data == nullptr) {
        return stats;
    }

    const uint8_t *bytes = static_cast<const uint8_t *>(data);
    std::unordered_map<uint32_t, uint32_t> histogram;

    for (uint32_t y = 0; y < height; y++) {
        const uint8_t *row = bytes + size_t(y) * size_t(width) * 4;
        for (uint32_t x = 0; (x + ReadbackSampleStride) <= width; x += ReadbackSampleStride) {
            const uint8_t *pixel = row + size_t(x) * 4;
            const uint32_t value = uint32_t(pixel[0]) | (uint32_t(pixel[1]) << 8) | (uint32_t(pixel[2]) << 16) | (uint32_t(pixel[3]) << 24);
            stats.sampled++;
            if ((pixel[0] | pixel[1] | pixel[2]) != 0) {
                stats.nonzero++;
            }
            else {
                stats.black++;
            }
            histogram[value]++;
        }
    }

    stats.distinct = uint32_t(histogram.size());
    for (const auto &entry : histogram) {
        if (entry.second > stats.dominantCount) {
            stats.dominantCount = entry.second;
            stats.dominantBGR = entry.first;
        }
    }

    return stats;
}

struct FrameRunResult {
    const char *label = "";
    uint32_t requested = 0;
    uint32_t presented = 0;
    uint32_t acquireFailures = 0;
    uint32_t submitFailures = 0;
    uint32_t presentFailures = 0;
    double elapsed = 0.0;

    bool clean() const {
        return (presented == requested) && (acquireFailures == 0) && (submitFailures == 0) && (presentFailures == 0);
    }
};

// ------------------------------------------------------------------ raw swap chain view

// A swap chain the probe drives by hand: either one it created for the bisection
// or a view over RT64's own VkSwapchainKHR (ALT). Only images + one pre-recorded
// clear/copy buffer per image are needed.
struct RawSwapChain {
    VkSwapchainKHR vk = VK_NULL_HANDLE;
    bool ownsSwapChain = false;
    const char *label = "";
    std::vector<VkImage> images;
    std::vector<VkCommandBuffer> cmds;
    uint32_t width = 0;
    uint32_t height = 0;
    VkFormat format = VK_FORMAT_UNDEFINED;
};

struct ScanoutParams {
    uint32_t minImageCount = 0;
    VkFormat format = VK_FORMAT_UNDEFINED;
    VkColorSpaceKHR colorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
    VkExtent2D extent = {};
    uint32_t arrayLayers = 1;
    VkImageUsageFlags usage = 0;
    VkSharingMode sharing = VK_SHARING_MODE_EXCLUSIVE;
    VkSurfaceTransformFlagBitsKHR preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    VkCompositeAlphaFlagBitsKHR compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR;
    VkBool32 clipped = VK_TRUE;
};

static bool isRgbaSurfaceFormat(VkFormat format) {
    switch (format) {
        case VK_FORMAT_R8G8B8A8_UNORM:
        case VK_FORMAT_R8G8B8A8_SRGB:
            return true;
        default:
            return false;
    }
}

int main() {
    say("================================================================");
    say("  Pokemon Stadium PS4 — Phase 6.C-diag round 2                   ");
    say("  H1 command-buffer execution / H2 swap-chain bisection         ");
    say("================================================================");

    // =================================================== STEP 1: instance
    PFN_vkGetInstanceProcAddr loader = reinterpret_cast<PFN_vkGetInstanceProcAddr>(&vk_icdGetInstanceProcAddr);
    RT64::SetVulkanLoaderHook(loader);

    std::unique_ptr<RT64::RenderInterface> renderInterface = RT64::CreateVulkanInterface();
    if (renderInterface == nullptr) {
        idle("GATE_C1_FAIL: RT64::CreateVulkanInterface returned null");
    }

    RT64::VulkanInterface *vulkanInterface = static_cast<RT64::VulkanInterface *>(renderInterface.get());
    if (!vulkanInterface->isValid()) {
        idle("GATE_C1_FAIL: RT64 VulkanInterface is not valid");
    }

    say("GATE_C1_INSTANCE ok (shaderFormat=%s, apiVersion=%u.%u)",
        shaderFormatName(renderInterface->getCapabilities().shaderFormat),
        VK_VERSION_MAJOR(vulkanInterface->appInfo.apiVersion), VK_VERSION_MINOR(vulkanInterface->appInfo.apiVersion));

    // ================================================= STEP 2: device
    std::unique_ptr<RT64::RenderDevice> device = renderInterface->createDevice();
    if (device == nullptr) {
        idle("GATE_C1_FAIL: RT64 RenderInterface::createDevice() returned null");
    }

    RT64::VulkanDevice *vulkanDevice = static_cast<RT64::VulkanDevice *>(device.get());
    const RT64::RenderDeviceDescription &desc = device->getDescription();
    const RT64::RenderDeviceCapabilities &caps = device->getCapabilities();
    const VkDevice vkDevice = vulkanDevice->vk;

    say("GATE_C1_DEVICE ok '%s' vendor=0x%04X dvm=%llu MiB presentWait=%u displayTiming=%u",
        desc.name.c_str(), unsigned(desc.vendor), (unsigned long long)(desc.dedicatedVideoMemory / (1024ull * 1024ull)),
        uint32_t(caps.presentWait), uint32_t(caps.displayTiming));

    // ============================================== STEP 3: RT64 swap chain
    std::unique_ptr<RT64::RenderCommandQueue> queue = device->createCommandQueue(RT64::RenderCommandListType::DIRECT);
    if (!queue) {
        idle("GATE_C1_FAIL: createCommandQueue(DIRECT)");
    }

    RT64::VulkanCommandQueue *vulkanQueue = static_cast<RT64::VulkanCommandQueue *>(queue.get());

    std::unique_ptr<RT64::RenderSwapChain> swapChain = queue->createSwapChain(nullptr, SwapChainBufferCount, RT64::RenderFormat::B8G8R8A8_UNORM);
    if (!swapChain) {
        idle("GATE_C1_FAIL: createSwapChain returned null");
    }

    RT64::VulkanSwapChain *vulkanSwapChain = static_cast<RT64::VulkanSwapChain *>(swapChain.get());
    if (vulkanSwapChain->surface == VK_NULL_HANDLE) {
        idle("GATE_C1_FAIL: VulkanSwapChain has no VkSurfaceKHR (see stderr)");
    }

    const VkSurfaceKHR scanoutSurface = vulkanSwapChain->surface;
    VkSurfaceCapabilitiesKHR surfaceCaps = {};
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(vulkanDevice->physicalDevice, scanoutSurface, &surfaceCaps);
    say("GATE_C1_CAPS currentExtent=%ux%u min=%ux%u max=%ux%u images=%u..%u usage=0x%X transform=0x%X alpha=0x%X",
        surfaceCaps.currentExtent.width, surfaceCaps.currentExtent.height,
        surfaceCaps.minImageExtent.width, surfaceCaps.minImageExtent.height,
        surfaceCaps.maxImageExtent.width, surfaceCaps.maxImageExtent.height,
        surfaceCaps.minImageCount, surfaceCaps.maxImageCount,
        unsigned(surfaceCaps.supportedUsageFlags), unsigned(surfaceCaps.currentTransform),
        unsigned(surfaceCaps.supportedCompositeAlpha));

    uint32_t surfaceFormatCount = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(vulkanDevice->physicalDevice, scanoutSurface, &surfaceFormatCount, nullptr);
    std::vector<VkSurfaceFormatKHR> surfaceFormats(surfaceFormatCount);
    if (surfaceFormatCount > 0) {
        vkGetPhysicalDeviceSurfaceFormatsKHR(vulkanDevice->physicalDevice, scanoutSurface, &surfaceFormatCount, surfaceFormats.data());
    }
    say("GATE_C1_FORMATS %u surface format(s)", surfaceFormatCount);
    for (uint32_t i = 0; i < surfaceFormatCount && i < 8; i++) {
        say("GATE_C1_FORMATS   [%u] format=%d colorSpace=%d", i, int(surfaceFormats[i].format), int(surfaceFormats[i].colorSpace));
    }

    if (!swapChain->resize()) {
        say("GATE_C1_FAIL: VulkanSwapChain::resize() returned false");
        idle("GATE_C1_FAIL: swap chain creation");
    }
    if ((vulkanSwapChain->vk == VK_NULL_HANDLE) || (swapChain->getTextureCount() == 0)) {
        idle("GATE_C1_FAIL: swap chain has no VkSwapchainKHR or no images");
    }

    const uint32_t width = swapChain->getWidth();
    const uint32_t height = swapChain->getHeight();

    say("GATE_C1_SWAPCHAIN ok VkSwapchainKHR=%p %ux%u images=%u format=%d presentMode=%d vsync=%u",
        (void *)vulkanSwapChain->vk, width, height, swapChain->getTextureCount(),
        int(vulkanSwapChain->pickedSurfaceFormat.format), int(vulkanSwapChain->createdPresentMode),
        uint32_t(swapChain->isVsyncEnabled()));

    // The authoritative RT64 parameter set, straight from the struct resize() filled.
    const VkSwapchainCreateInfoKHR paramsRT64 = vulkanSwapChain->createInfo;

    // ================================================== STEP 4: queues (H1)
    VkQueue manualQueue = VK_NULL_HANDLE;
    vkGetDeviceQueue(vkDevice, 0, 0, &manualQueue);
    say("GATE_C2_QUEUE rt64 family=%u index=%u handle=%p",
        vulkanQueue->familyIndex, vulkanQueue->queueIndex, (void *)vulkanQueue->queue->vk);
    say("GATE_C2_QUEUE manual vkGetDeviceQueue(family=0,index=0) handle=%p same=%u",
        (void *)manualQueue, uint32_t(manualQueue == vulkanQueue->queue->vk));

    // =========================================== STEP 5: C2 — RT64 frames (H1/H3)
    std::unique_ptr<RT64::RenderCommandList> commandList = queue->createCommandList(RT64::RenderCommandListType::DIRECT);
    std::unique_ptr<RT64::RenderCommandSemaphore> acquiredSemaphore = device->createCommandSemaphore();
    std::unique_ptr<RT64::RenderCommandSemaphore> drawSemaphore = device->createCommandSemaphore();
    std::unique_ptr<RT64::RenderCommandFence> fence = device->createCommandFence();
    if (!commandList || !acquiredSemaphore || !drawSemaphore || !fence) {
        idle("GATE_C2_FAIL: command list / semaphores / fence");
    }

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
        idle("GATE_C2_FAIL: createFramebuffer for swap chain images");
    }
    say("GATE_C2_FRAMEBUFFERS ok (%u framebuffers, %ux%u)", uint32_t(framebuffers.size()), width, height);

    std::unique_ptr<RT64::RenderBuffer> readbackBuffer = device->createBuffer(RT64::RenderBufferDesc::ReadbackBuffer(uint64_t(width) * uint64_t(height) * 4ull));
    if (!readbackBuffer) {
        idle("GATE_C2_FAIL: readback buffer allocation");
    }
    RT64::VulkanBuffer *vulkanReadback = static_cast<RT64::VulkanBuffer *>(readbackBuffer.get());
    say("GATE_C2_READBACK_BUFFER ok %llu bytes host-visible", (unsigned long long)(uint64_t(width) * uint64_t(height) * 4ull));

    auto readbackAndLog = [&](const char *label, uint32_t frame, VkFormat format) -> ReadbackStats {
        void *data = readbackBuffer->map(0, nullptr);
        const ReadbackStats stats = analyzeReadback(data, width, height);
        readbackBuffer->unmap(0, nullptr);

        const bool rgba = isRgbaSurfaceFormat(format);
        const uint32_t byteR = rgba ? 0 : 2;
        const uint32_t byteB = rgba ? 2 : 0;
        const uint8_t *raw = reinterpret_cast<const uint8_t *>(&stats.dominantBGR);
        const uint32_t r = raw[byteR];
        const uint32_t g = raw[1];
        const uint32_t b = raw[byteB];
        const double nonzeroPercent = (stats.sampled > 0) ? (100.0 * double(stats.nonzero) / double(stats.sampled)) : 0.0;

        say("GATE_C2_READBACK [%s] frame=%u format=%d sampled=%u nonzero=%u (%.1f%%) black=%u distinct=%u",
            label, frame, int(format), stats.sampled, stats.nonzero, nonzeroPercent, stats.black, stats.distinct);
        say("GATE_C2_READBACK [%s] frame=%u dominant=#%02X%02X%02X (%u/%u)",
            label, frame, r, g, b, stats.dominantCount, stats.sampled);
        return stats;
    };

    // Image -> host buffer copy recorded into an RT64 command list. RT64's RHI has
    // no image-to-buffer copy, so the vkCmd* is raw while the layout transitions
    // stay RHI barriers (keeping VulkanTexture's tracked layout correct).
    auto recordImageToBufferCopy = [&](RT64::RenderCommandList *list, RT64::RenderTexture *texture) {
        RT64::VulkanCommandList *vulkanCommandList = static_cast<RT64::VulkanCommandList *>(list);
        RT64::VulkanTexture *vulkanTexture = static_cast<RT64::VulkanTexture *>(texture);
        VkBufferImageCopy region = {};
        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.layerCount = 1;
        region.imageExtent = { width, height, 1 };
        vkCmdCopyImageToBuffer(vulkanCommandList->vk, vulkanTexture->vk, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
            vulkanReadback->vk, 1, &region);
    };

    auto runRt64Frames = [&](uint32_t frameCount, bool withReadback, const char *label) -> FrameRunResult {
        FrameRunResult result;
        result.label = label;
        result.requested = frameCount;

        const double startTime = nowSeconds();
        for (uint32_t frame = 0; frame < frameCount; frame++) {
            uint32_t imageIndex = 0;
            if (!swapChain->acquireTexture(acquiredSemaphore.get(), &imageIndex)) {
                result.acquireFailures++;
                say("GATE_C2_WARN [%s] acquireTexture failed at frame %u", label, frame);
                break;
            }
            if (imageIndex >= framebuffers.size()) {
                say("GATE_C2_FAIL [%s] image index %u outside the framebuffer set", label, imageIndex);
                break;
            }

            const bool isReadbackFrameA = withReadback && (frame == ReadbackFrameA);
            const bool doReadback = withReadback && ((frame == ReadbackFrameA) || (frame == ReadbackFrameB));

            RT64::RenderTexture *swapChainTexture = swapChain->getTexture(imageIndex);
            commandList->begin();
            commandList->barriers(RT64::RenderBarrierStage::GRAPHICS, RT64::RenderTextureBarrier(swapChainTexture, RT64::RenderTextureLayout::COLOR_WRITE));
            commandList->setFramebuffer(framebuffers[imageIndex].get());
            commandList->clearColor(0, SignatureWhite);
            if (doReadback) {
                commandList->barriers(RT64::RenderBarrierStage::NONE, RT64::RenderTextureBarrier(swapChainTexture, RT64::RenderTextureLayout::COPY_SOURCE));
                recordImageToBufferCopy(commandList.get(), swapChainTexture);
            }
            commandList->barriers(RT64::RenderBarrierStage::NONE, RT64::RenderTextureBarrier(swapChainTexture, RT64::RenderTextureLayout::PRESENT));
            commandList->end();

            {
                const RT64::RenderCommandList *lists = commandList.get();
                RT64::RenderCommandSemaphore *waitSemaphore = acquiredSemaphore.get();
                RT64::RenderCommandSemaphore *signalSemaphore = doReadback ? nullptr : drawSemaphore.get();
                queue->executeCommandLists(&lists, 1, &waitSemaphore, 1, &signalSemaphore, doReadback ? 0 : 1, fence.get());
                queue->waitForCommandFence(fence.get());
            }

            if (doReadback) {
                // H1 probe: the queue must be idle before the copy is read, and the
                // same buffer is read again ~1 s later without rendering anything.
                const VkResult idleResult = vkQueueWaitIdle(vulkanQueue->queue->vk);
                say("GATE_C2_SUBMIT [%s] frame=%u submit=no-rhi-error fence=ok queueWaitIdle=%s(%d)",
                    label, frame, vkResultName(idleResult), int(idleResult));

                const ReadbackStats first = readbackAndLog(label, frame, vulkanSwapChain->pickedSurfaceFormat.format);

                if (isReadbackFrameA) {
                    sleep(1);
                    say("GATE_C2_READBACK [%s] frame=%u re-read after 1 s (no render in between)", label, frame);
                    const ReadbackStats again = readbackAndLog(label, frame, vulkanSwapChain->pickedSurfaceFormat.format);
                    say("GATE_C2_READBACK [%s] frame=%u stable=%u (same dominant=%u, same nonzero=%u)",
                        label, frame,
                        uint32_t((again.dominantBGR == first.dominantBGR) && (again.nonzero == first.nonzero)),
                        uint32_t(again.dominantBGR == first.dominantBGR),
                        uint32_t(again.nonzero == first.nonzero));
                }

                if (caps.presentWait) {
                    swapChain->wait();
                }
                if (!swapChain->present(imageIndex, nullptr, 0)) {
                    result.presentFailures++;
                    say("GATE_C2_WARN [%s] present failed at frame %u", label, frame);
                    break;
                }
                result.presented++;
                continue;
            }

            if (caps.presentWait) {
                swapChain->wait();
            }
            RT64::RenderCommandSemaphore *presentWaitSemaphore = drawSemaphore.get();
            if (!swapChain->present(imageIndex, &presentWaitSemaphore, 1)) {
                result.presentFailures++;
                say("GATE_C2_WARN [%s] present failed at frame %u", label, frame);
                break;
            }
            result.presented++;
        }

        result.elapsed = nowSeconds() - startTime;
        const double fps = (result.elapsed > 0.0) ? (double(result.presented) / result.elapsed) : 0.0;
        say("GATE_C2_METRICS [%s] frames=%u/%u errors(acquire=%u submit=%u present=%u) elapsed=%.3f s fps=%.2f",
            label, result.presented, result.requested, result.acquireFailures, result.submitFailures,
            result.presentFailures, result.elapsed, fps);
        return result;
    };

    const FrameRunResult rt64Run = runRt64Frames(TargetFrames, true, "RT64");

    // ============================================ STEP 6: raw swap chain machinery
    VkCommandPool rawPool = VK_NULL_HANDLE;
    VkSemaphore rawAcquired = VK_NULL_HANDLE;
    VkSemaphore rawRendered = VK_NULL_HANDLE;

    {
        VkCommandPoolCreateInfo poolInfo = {};
        poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        poolInfo.queueFamilyIndex = vulkanQueue->familyIndex;
        VkResult res = vkCreateCommandPool(vkDevice, &poolInfo, nullptr, &rawPool);
        if (res != VK_SUCCESS) {
            say("GATE_C2_ALT FAIL: vkCreateCommandPool %s(%d)", vkResultName(res), int(res));
        }

        VkSemaphoreCreateInfo semaphoreInfo = {};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        res = vkCreateSemaphore(vkDevice, &semaphoreInfo, nullptr, &rawAcquired);
        if (res != VK_SUCCESS) {
            say("GATE_C2_ALT FAIL: vkCreateSemaphore(acquired) %s(%d)", vkResultName(res), int(res));
        }
        res = vkCreateSemaphore(vkDevice, &semaphoreInfo, nullptr, &rawRendered);
        if (res != VK_SUCCESS) {
            say("GATE_C2_ALT FAIL: vkCreateSemaphore(rendered) %s(%d)", vkResultName(res), int(res));
        }
    }

    // UNDEFINED -> GENERAL -> clear -> [copy] -> PRESENT_SRC, for every image.
    auto recordRawBuffers = [&](RawSwapChain &sc, const RT64::RenderColor &color, bool includeCopy) -> bool {
        const uint32_t imageCount = uint32_t(sc.images.size());
        VkCommandBufferAllocateInfo allocInfo = {};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.commandPool = rawPool;
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocInfo.commandBufferCount = imageCount;
        sc.cmds.resize(imageCount);
        if (vkAllocateCommandBuffers(vkDevice, &allocInfo, sc.cmds.data()) != VK_SUCCESS) {
            return false;
        }

        VkImageSubresourceRange range = {};
        range.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        range.levelCount = 1;
        range.layerCount = 1;

        VkClearColorValue clearValue = {};
        clearValue.float32[0] = color.r;
        clearValue.float32[1] = color.g;
        clearValue.float32[2] = color.b;
        clearValue.float32[3] = color.a;

        for (uint32_t i = 0; i < imageCount; i++) {
            VkCommandBuffer cmd = sc.cmds[i];
            VkCommandBufferBeginInfo beginInfo = {};
            beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
            if (vkBeginCommandBuffer(cmd, &beginInfo) != VK_SUCCESS) {
                return false;
            }

            VkImageMemoryBarrier toGeneral = {};
            toGeneral.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
            toGeneral.srcAccessMask = 0;
            toGeneral.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
            toGeneral.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED; // contents are discarded; we clear the whole image
            toGeneral.newLayout = VK_IMAGE_LAYOUT_GENERAL;
            toGeneral.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            toGeneral.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            toGeneral.image = sc.images[i];
            toGeneral.subresourceRange = range;
            vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT, 0,
                0, nullptr, 0, nullptr, 1, &toGeneral);

            vkCmdClearColorImage(cmd, sc.images[i], VK_IMAGE_LAYOUT_GENERAL, &clearValue, 1, &range);

            if (includeCopy) {
                VkBufferImageCopy region = {};
                region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
                region.imageSubresource.layerCount = 1;
                region.imageExtent = { sc.width, sc.height, 1 };
                vkCmdCopyImageToBuffer(cmd, sc.images[i], VK_IMAGE_LAYOUT_GENERAL, vulkanReadback->vk, 1, &region);
            }

            VkImageMemoryBarrier toPresent = {};
            toPresent.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
            toPresent.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            toPresent.dstAccessMask = 0;
            toPresent.oldLayout = VK_IMAGE_LAYOUT_GENERAL;
            toPresent.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
            toPresent.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            toPresent.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            toPresent.image = sc.images[i];
            toPresent.subresourceRange = range;
            vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, 0,
                0, nullptr, 0, nullptr, 1, &toPresent);

            if (vkEndCommandBuffer(cmd) != VK_SUCCESS) {
                return false;
            }
        }

        return true;
    };

    auto releaseRawSwapChain = [&](RawSwapChain &sc, bool destroySwapChain) {
        if (!sc.cmds.empty()) {
            vkFreeCommandBuffers(vkDevice, rawPool, uint32_t(sc.cmds.size()), sc.cmds.data());
            sc.cmds.clear();
        }
        if (destroySwapChain && sc.ownsSwapChain && (sc.vk != VK_NULL_HANDLE)) {
            vkDestroySwapchainKHR(vkDevice, sc.vk, nullptr);
            sc.vk = VK_NULL_HANDLE;
        }
        sc.images.clear();
    };

    // Drives one swap chain with the triangle's exact cycle on the manual queue.
    auto runRawFrames = [&](RawSwapChain &sc, uint32_t frameCount, int32_t readbackFrame, const char *label) -> FrameRunResult {
        FrameRunResult result;
        result.label = label;
        result.requested = frameCount;

        const double startTime = nowSeconds();
        for (uint32_t frame = 0; frame < frameCount; frame++) {
            uint32_t imageIndex = 0;
            VkResult res = vkAcquireNextImageKHR(vkDevice, sc.vk, UINT64_MAX, rawAcquired, VK_NULL_HANDLE, &imageIndex);
            if ((res != VK_SUCCESS) && (res != VK_SUBOPTIMAL_KHR)) {
                result.acquireFailures++;
                say("GATE_C2_ALT [%s] vkAcquireNextImageKHR %s(%d) at frame %u", label, vkResultName(res), int(res), frame);
                break;
            }
            if (imageIndex >= sc.cmds.size()) {
                say("GATE_C2_ALT [%s] image index %u outside the recorded set", label, imageIndex);
                break;
            }

            const VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
            VkSubmitInfo submitInfo = {};
            submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            submitInfo.waitSemaphoreCount = 1;
            submitInfo.pWaitSemaphores = &rawAcquired;
            submitInfo.pWaitDstStageMask = &waitStage;
            submitInfo.commandBufferCount = 1;
            submitInfo.pCommandBuffers = &sc.cmds[imageIndex];
            submitInfo.signalSemaphoreCount = 1;
            submitInfo.pSignalSemaphores = &rawRendered;
            res = vkQueueSubmit(manualQueue, 1, &submitInfo, VK_NULL_HANDLE);
            if (res != VK_SUCCESS) {
                result.submitFailures++;
                say("GATE_C2_ALT [%s] vkQueueSubmit %s(%d) at frame %u", label, vkResultName(res), int(res), frame);
                break;
            }

            VkPresentInfoKHR presentInfo = {};
            presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
            presentInfo.waitSemaphoreCount = 1;
            presentInfo.pWaitSemaphores = &rawRendered;
            presentInfo.swapchainCount = 1;
            presentInfo.pSwapchains = &sc.vk;
            presentInfo.pImageIndices = &imageIndex;
            res = vkQueuePresentKHR(manualQueue, &presentInfo);
            if ((res != VK_SUCCESS) && (res != VK_SUBOPTIMAL_KHR)) {
                result.presentFailures++;
                say("GATE_C2_ALT [%s] vkQueuePresentKHR %s(%d) at frame %u", label, vkResultName(res), int(res), frame);
                break;
            }

            res = vkQueueWaitIdle(manualQueue);
            if (res != VK_SUCCESS) {
                say("GATE_C2_ALT [%s] vkQueueWaitIdle %s(%d) at frame %u", label, vkResultName(res), int(res), frame);
                break;
            }

            result.presented++;
            if (readbackFrame >= 0 && (int32_t(frame) == readbackFrame)) {
                const ReadbackStats rawStats = readbackAndLog(label, frame, sc.format);
                if (strcmp(label, "ALT") == 0) {
                    const bool rgba = isRgbaSurfaceFormat(sc.format);
                    const uint8_t *raw = reinterpret_cast<const uint8_t *>(&rawStats.dominantBGR);
                    const uint32_t r = raw[rgba ? 0 : 2];
                    const uint32_t g = raw[1];
                    const uint32_t b = raw[rgba ? 2 : 0];
                    say("GATE_C2_ALT_READBACK frame=%u dominant=#%02X%02X%02X nonzero=%u/%u (white expected)",
                        frame, r, g, b, rawStats.nonzero, rawStats.sampled);
                }
            }
        }

        result.elapsed = nowSeconds() - startTime;
        const double fps = (result.elapsed > 0.0) ? (double(result.presented) / result.elapsed) : 0.0;
        say("GATE_C2_ALT [%s] frames=%u/%u errors(acquire=%u submit=%u present=%u) elapsed=%.3f s fps=%.2f",
            label, result.presented, result.requested, result.acquireFailures, result.submitFailures,
            result.presentFailures, result.elapsed, fps);
        return result;
    };

    // Presents a few more frames of the same colour, one second apart, so a human
    // watching the TV can actually see which segment is which.
    auto holdRawFrames = [&](RawSwapChain &sc, uint32_t count) {
        for (uint32_t i = 0; i < count; i++) {
            uint32_t imageIndex = 0;
            if (vkAcquireNextImageKHR(vkDevice, sc.vk, UINT64_MAX, rawAcquired, VK_NULL_HANDLE, &imageIndex) != VK_SUCCESS) {
                return;
            }
            if (imageIndex >= sc.cmds.size()) {
                return;
            }
            const VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
            VkSubmitInfo submitInfo = {};
            submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            submitInfo.waitSemaphoreCount = 1;
            submitInfo.pWaitSemaphores = &rawAcquired;
            submitInfo.pWaitDstStageMask = &waitStage;
            submitInfo.commandBufferCount = 1;
            submitInfo.pCommandBuffers = &sc.cmds[imageIndex];
            submitInfo.signalSemaphoreCount = 1;
            submitInfo.pSignalSemaphores = &rawRendered;
            if (vkQueueSubmit(manualQueue, 1, &submitInfo, VK_NULL_HANDLE) != VK_SUCCESS) {
                return;
            }
            VkPresentInfoKHR presentInfo = {};
            presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
            presentInfo.waitSemaphoreCount = 1;
            presentInfo.pWaitSemaphores = &rawRendered;
            presentInfo.swapchainCount = 1;
            presentInfo.pSwapchains = &sc.vk;
            presentInfo.pImageIndices = &imageIndex;
            vkQueuePresentKHR(manualQueue, &presentInfo);
            vkQueueWaitIdle(manualQueue);
            sleep(1);
        }
    };

    // ================================================ STEP 7: ALT (H1/H3, H2)
    // RT64's own VkSwapchainKHR, triangle cycle, readback on one frame.
    RawSwapChain altChain;
    altChain.label = "ALT";
    altChain.vk = vulkanSwapChain->vk;
    altChain.ownsSwapChain = false;
    altChain.width = width;
    altChain.height = height;
    altChain.format = vulkanSwapChain->pickedSurfaceFormat.format;
    for (uint32_t i = 0; i < swapChain->getTextureCount(); i++) {
        altChain.images.emplace_back(static_cast<RT64::VulkanTexture *>(swapChain->getTexture(i))->vk);
    }

    FrameRunResult altRun;
    bool altReady = (rawPool != VK_NULL_HANDLE) && (rawAcquired != VK_NULL_HANDLE) && (rawRendered != VK_NULL_HANDLE);
    if (altReady) {
        altReady = recordRawBuffers(altChain, SignatureWhite, true);
        if (!altReady) {
            say("GATE_C2_ALT FAIL: could not record the clear/copy command buffers");
        }
    }
    if (altReady) {
        say("GATE_C2_ALT setup ok (queue=manual family=0 index=0, %u images, white, readback at frame %u)",
            uint32_t(altChain.images.size()), AltReadbackFrame);
        altRun = runRawFrames(altChain, AltFrames, int32_t(AltReadbackFrame), "ALT");
        holdRawFrames(altChain, 2);
    }
    releaseRawSwapChain(altChain, false); // the swap chain belongs to RT64

    // ============================================ STEP 8: swap chain bisection (H2)
    ScanoutParams paramsTriangle;
    paramsTriangle.minImageCount = surfaceCaps.minImageCount + 1;
    if (paramsTriangle.minImageCount < 3) {
        paramsTriangle.minImageCount = 3;
    }
    if ((surfaceCaps.maxImageCount > 0) && (paramsTriangle.minImageCount > surfaceCaps.maxImageCount)) {
        paramsTriangle.minImageCount = surfaceCaps.maxImageCount;
    }
    paramsTriangle.format = (surfaceFormatCount > 0) ? surfaceFormats[0].format : VK_FORMAT_B8G8R8A8_UNORM;
    paramsTriangle.colorSpace = (surfaceFormatCount > 0) ? surfaceFormats[0].colorSpace : VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
    paramsTriangle.extent = surfaceCaps.currentExtent;
    if ((paramsTriangle.extent.width == UINT32_MAX) || (paramsTriangle.extent.width == 0)) {
        paramsTriangle.extent = { 1920, 1080 };
    }
    paramsTriangle.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    paramsTriangle.sharing = VK_SHARING_MODE_EXCLUSIVE;
    paramsTriangle.preTransform = surfaceCaps.currentTransform;
    paramsTriangle.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    paramsTriangle.presentMode = VK_PRESENT_MODE_FIFO_KHR;
    paramsTriangle.clipped = VK_TRUE;
    paramsTriangle.arrayLayers = 1;

    ScanoutParams paramsRt64;
    paramsRt64.minImageCount = paramsRT64.minImageCount;
    paramsRt64.format = paramsRT64.imageFormat;
    paramsRt64.colorSpace = paramsRT64.imageColorSpace;
    paramsRt64.extent = paramsRT64.imageExtent;
    paramsRt64.arrayLayers = paramsRT64.imageArrayLayers;
    paramsRt64.usage = paramsRT64.imageUsage;
    paramsRt64.sharing = paramsRT64.imageSharingMode;
    paramsRt64.preTransform = paramsRT64.preTransform;
    paramsRt64.compositeAlpha = paramsRT64.compositeAlpha;
    paramsRt64.presentMode = paramsRT64.presentMode;
    paramsRt64.clipped = paramsRT64.clipped;

    auto printParams = [&](const ScanoutParams &p, const char *which) {
        say("GATE_C2_BISECT_PARAMS_%s minImageCount=%u format=%d colorSpace=%d extent=%ux%u layers=%u usage=0x%X sharing=%d preTransform=0x%X compositeAlpha=0x%X presentMode=%d clipped=%u",
            which, p.minImageCount, int(p.format), int(p.colorSpace), p.extent.width, p.extent.height,
            p.arrayLayers, unsigned(p.usage), int(p.sharing), unsigned(p.preTransform),
            unsigned(p.compositeAlpha), int(p.presentMode), unsigned(p.clipped));
    };

    printParams(paramsTriangle, "A(triangle)");
    printParams(paramsRt64, "B(rt64)");

    // Textual diff, field by field.
    {
        char diff[256] = { 0 };
        auto append = [&diff](const char *name) {
            if (diff[0] != '\0') {
                strcat(diff, ",");
            }
            strncat(diff, name, sizeof(diff) - strlen(diff) - 1);
        };
        if (paramsTriangle.minImageCount != paramsRt64.minImageCount) append("minImageCount");
        if (paramsTriangle.format != paramsRt64.format) append("format");
        if (paramsTriangle.colorSpace != paramsRt64.colorSpace) append("colorSpace");
        if ((paramsTriangle.extent.width != paramsRt64.extent.width) || (paramsTriangle.extent.height != paramsRt64.extent.height)) append("extent");
        if (paramsTriangle.usage != paramsRt64.usage) append("usage");
        if (paramsTriangle.sharing != paramsRt64.sharing) append("sharing");
        if (paramsTriangle.preTransform != paramsRt64.preTransform) append("preTransform");
        if (paramsTriangle.compositeAlpha != paramsRt64.compositeAlpha) append("compositeAlpha");
        if (paramsTriangle.presentMode != paramsRt64.presentMode) append("presentMode");
        if (paramsTriangle.clipped != paramsRt64.clipped) append("clipped");
        if (paramsTriangle.arrayLayers != paramsRt64.arrayLayers) append("arrayLayers");
        say("GATE_C2_BISECT_DIFF diff=%s", (diff[0] != '\0') ? diff : "none");
    }

    // The surface keeps a single swap chain at a time: RT64's goes away first.
    {
        const VkResult idleResult = vkQueueWaitIdle(manualQueue);
        say("GATE_C2_BISECT drain queue before recreating: %s(%d)", vkResultName(idleResult), int(idleResult));
        vulkanSwapChain->releaseImageViews();
        vulkanSwapChain->releaseSwapChain();
        say("GATE_C2_BISECT RT64 swap chain released (surface stays alive for the bisection)");
    }

    auto runBisectVariant = [&](const ScanoutParams &params, const RT64::RenderColor &color, bool includeCopy,
                                const char *label, ScanoutParams *usedParams) -> FrameRunResult {
        FrameRunResult result;
        result.label = label;
        result.requested = BisectFrames;

        VkSwapchainCreateInfoKHR createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        createInfo.surface = scanoutSurface;
        createInfo.minImageCount = params.minImageCount;
        createInfo.imageFormat = params.format;
        createInfo.imageColorSpace = params.colorSpace;
        createInfo.imageExtent = params.extent;
        createInfo.imageArrayLayers = params.arrayLayers;
        createInfo.imageUsage = includeCopy ? (params.usage | VK_IMAGE_USAGE_TRANSFER_SRC_BIT) : params.usage;
        createInfo.imageSharingMode = params.sharing;
        createInfo.preTransform = params.preTransform;
        createInfo.compositeAlpha = params.compositeAlpha;
        createInfo.presentMode = params.presentMode;
        createInfo.clipped = params.clipped;
        createInfo.oldSwapchain = VK_NULL_HANDLE;

        if (usedParams != nullptr) {
            *usedParams = params;
            usedParams->usage = createInfo.imageUsage;
        }

        say("GATE_C2_BISECT [%s] creating: images=%u format=%d extent=%ux%u usage=0x%X preTransform=0x%X compositeAlpha=0x%X presentMode=%d clipped=%u",
            label, createInfo.minImageCount, int(createInfo.imageFormat), createInfo.imageExtent.width,
            createInfo.imageExtent.height, unsigned(createInfo.imageUsage), unsigned(createInfo.preTransform),
            unsigned(createInfo.compositeAlpha), int(createInfo.presentMode), unsigned(createInfo.clipped));

        RawSwapChain sc;
        sc.label = label;
        sc.ownsSwapChain = true;
        sc.width = createInfo.imageExtent.width;
        sc.height = createInfo.imageExtent.height;
        sc.format = createInfo.imageFormat;

        VkResult res = vkCreateSwapchainKHR(vkDevice, &createInfo, nullptr, &sc.vk);
        if (res != VK_SUCCESS) {
            say("GATE_C2_BISECT [%s] vkCreateSwapchainKHR %s(%d)", label, vkResultName(res), int(res));
            return result;
        }

        uint32_t imageCount = 0;
        vkGetSwapchainImagesKHR(vkDevice, sc.vk, &imageCount, nullptr);
        sc.images.resize(imageCount);
        vkGetSwapchainImagesKHR(vkDevice, sc.vk, &imageCount, sc.images.data());
        say("GATE_C2_BISECT [%s] created VkSwapchainKHR=%p images=%u", label, (void *)sc.vk, imageCount);

        if (!sc.images.empty() && recordRawBuffers(sc, color, includeCopy)) {
            result = runRawFrames(sc, BisectFrames, includeCopy ? int32_t(BisectReadbackFrame) : -1, label);
            if (includeCopy) {
                holdRawFrames(sc, 2);
            }
            else {
                say("GATE_C2_BISECT [%s] no readback: imageUsage has no TRANSFER_SRC (triangle-exact params)", label);
                holdRawFrames(sc, 2);
            }
        }

        releaseRawSwapChain(sc, true);
        return result;
    };

    FrameRunResult bisectGreenRun;
    FrameRunResult bisectGreenTwinRun;
    FrameRunResult bisectRedRun;
    FrameRunResult bisectIsoRun;
    bool ranIso = false;
    ScanoutParams paramsIso;

    if (rawPool != VK_NULL_HANDLE) {
        // (a) triangle-exact parameters, GREEN, no readback (no TRANSFER_SRC in the
        //     triangle's usage, and adding it would stop being "exact").
        bisectGreenRun = runBisectVariant(paramsTriangle, SignatureGreen, false, "TRIANGLE", nullptr);

        // (a') the same parameters plus TRANSFER_SRC, so the image can be read back.
        //     YELLOW on purpose: if GREEN paints and YELLOW does not, the usage bit
        //     itself is what breaks the flip.
        ScanoutParams paramsTriangleCopy = paramsTriangle;
        bisectGreenTwinRun = runBisectVariant(paramsTriangleCopy, SignatureYellow, true, "TRIANGLE+SRC", &paramsTriangleCopy);

        // (b) RT64's own parameters, RED.
        bisectRedRun = runBisectVariant(paramsRt64, SignatureRed, true, "RT64", nullptr);

        // (c) only if exactly one field other than imageCount/usage differs.
        ScanoutParams isolated = paramsRt64;
        const char *isolatedField = nullptr;
        if (paramsTriangle.preTransform != paramsRt64.preTransform) {
            isolated.preTransform = paramsTriangle.preTransform;
            isolatedField = "preTransform";
        }
        else if (paramsTriangle.format != paramsRt64.format) {
            isolated.format = paramsTriangle.format;
            isolatedField = "format";
        }
        else if (paramsTriangle.compositeAlpha != paramsRt64.compositeAlpha) {
            isolated.compositeAlpha = paramsTriangle.compositeAlpha;
            isolatedField = "compositeAlpha";
        }

        if (isolatedField != nullptr) {
            say("GATE_C2_BISECT isolating field=%s (RT64 params with the triangle value, MAGENTA)", isolatedField);
            bisectIsoRun = runBisectVariant(isolated, SignatureMagenta, true, "ISOLATED", &paramsIso);
            ranIso = true;
        }
        else {
            say("GATE_C2_BISECT no isolated variant: no divergent field besides imageCount/usage");
        }
    }

    // ==================================================== STEP 9: summary
    say("GATE_C2_SUMMARY rt64=%u/%u alt=%u/%u bisect_green=%u/%u green_src=%u/%u bisect_red=%u/%u isolated=%s",
        rt64Run.presented, rt64Run.requested, altRun.presented, altRun.requested,
        bisectGreenRun.presented, bisectGreenRun.requested, bisectGreenTwinRun.presented, bisectGreenTwinRun.requested,
        bisectRedRun.presented, bisectRedRun.requested, ranIso ? "ran" : "skipped");
    say("GATE_C2_SUMMARY clean rt64=%u alt=%u green=%u green_src=%u red=%u",
        uint32_t(rt64Run.clean()), uint32_t(altRun.clean()), uint32_t(bisectGreenRun.clean()),
        uint32_t(bisectGreenTwinRun.clean()), uint32_t(bisectRedRun.clean()));
    say("GATE_C2_HINT colours: RT64/ALT=white, green=triangle-exact, yellow=triangle+TRANSFER_SRC, red=RT64 params, magenta=isolated field");

    const bool allClean = rt64Run.clean() && altReady && altRun.clean() &&
        bisectGreenRun.clean() && bisectGreenTwinRun.clean() && bisectRedRun.clean() &&
        (!ranIso || bisectIsoRun.clean());

    if (!allClean) {
        idle("GATE_C2_FAIL: a segment did not complete cleanly (see GATE_C2_SUMMARY)");
    }

    say("GATE_C2_PASS all segments presented (bisection complete)");
    idle("GATE_C2 done");
}
