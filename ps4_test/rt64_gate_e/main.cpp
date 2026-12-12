/*
 * Pokemon Stadium Recomp - Phase 6.E, Gates E1 + E2
 * SPDX-License-Identifier: MIT
 *
 * WHAT THIS IS
 *   Gate D proved geometry through the raw RHI. This probe builds the REAL
 *   RT64::Application (the same object the game uses), feeds it a synthetic N64
 *   core with a VI framebuffer in RDRAM, and asks it to present frames:
 *
 *     app->updateScreen()
 *       -> State::updateScreen(VI)        copies the VI framebuffer out of RDRAM
 *       -> PresentQueue::advanceToNextPresent()
 *       -> PresentQueue::threadPresent()  builds a color target from that RAM
 *       -> VIRenderer::render()           the VI pipeline draws it onto the swap chain
 *       -> VulkanSwapChain::present()
 *
 *   No display lists are processed: the VI framebuffer is filled by the CPU, so
 *   the path exercised is exactly the "VI points at RAM that the RDP never
 *   touched" path (RT64's present.storage fallback), which is also what a real
 *   title uses for CPU-rendered frames.
 *
 * CORE RECIPE (mirrors src/main/rt64_render_context.cpp:266-344)
 *   Core{ window, HEADER, RDRAM, DMEM, IMEM, MI_INTR_REG, DPC_*_REG, VI_*_REG,
 *   checkInterrupts }, ApplicationConfiguration{ useConfigurationFile = false,
 *   detectDataPath = false }, userConfig.graphicsAPI = Vulkan, then setup(0).
 *
 * VI GEOMETRY (derived from src/hle/rt64_vi.cpp)
 *   status.type = VI_STATUS_TYPE_16_BIT (2)  -> fbSiz = G_IM_SIZ_16b, RGBA16
 *   width = 320, xScale = yScale = 1024      -> xScaleFloat = yScaleFloat = 1
 *   vRegion.vStart = 0, vEnd = 476           -> heightEstimate 238, +2 -> 240
 *   hRegion.hStart = 108 (> 0 makes VI::visible() true)
 *   origin = fbAddress + width * 2           -> VI::fbAddress() == fbAddress
 *
 * DOUBLE LOGGING (new probe standard)
 *   say() writes the kernel log, stdout AND appends to /data/gate_log.txt, which
 *   _fetch_console_log.ps1 pulls over FTP. The file is truncated at startup so
 *   every run starts clean (the fetch does not delete the remote copy). If
 *   /data is not writable under the sandbox, one line says so and logging
 *   continues through klog only.
 *
 * NEVER RETURNS FROM main(): Phase 5.3E lesson.
 */

#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <memory>
#include <unistd.h>

#include <orbis/libkernel.h>
#include <orbis/GnmDriver.h> // real prototype: int32_t sceGnmSubmitDone(void);

#include "hle/rt64_application.h"
#include "vulkan/rt64_vulkan.h"

extern "C" PFN_vkVoidFunction vk_icdGetInstanceProcAddr(VkInstance instance, const char *pName);

// ------------------------------------------------------------------ exit hygiene
// The console's suspend/close path waits for the title to signal "all command
// buffers for this frame were submitted" (sceGnmSubmitDone). GNM titles call it
// every frame; a RADV/WSI-driven app can reach an idle state without a pending
// submitDone, and the kernel then faults during suspend with
// CPU_FAULT_SUBMITDONE_TIMEOUT_IN_SUSPEND_ASYNC ("Can't suspend pid. submitDone()
// is not called"), which the user sees as CE-34878-0.
//
// Remedy, in two parts:
//   A) signal once when the renderer goes idle, closing whatever the last frame
//      left open;
//   B) while the app is behind the system UI (PS menu) or in background, keep
//      signalling, because that is the state every close/suspend starts in.
//
// The status query is the OpenOrbis stub symbol sceSystemServiceGetStatus. The
// bundle header declares it with no arguments (OpenOrbis style), so the Sony
// signature is declared here under a different C++ name with the real symbol as
// its asm label. Struct layout follows the documented SceSystemServiceStatus
// (s32 event count, then the boolean flags); the reserved tail is oversized on
// purpose so a newer firmware cannot overflow the buffer.
struct SystemServiceStatusCompat {
    int32_t eventCount;
    bool systemUiOverlaid;
    bool inBackground;
    bool cpuMode7Normal;
    bool liveStreaming;
    bool outOfVrArea;
    uint8_t reserved[251];
};

extern "C" int32_t sceSystemServiceGetStatusCompat(SystemServiceStatusCompat *status) asm("sceSystemServiceGetStatus");

static bool gGpuInitialized = false;


// The project's RT64 fork calls this from the display list interpreter (a PSR
// debug probe implemented by the game executable, see extras.c). This probe
// processes no display lists, so the hook exists only to satisfy the link.
extern "C" void pkmnstadium_gdl_walk_snapshot(uint32_t target_vaddr, uint32_t parent_vaddr, const uint8_t *head_ptr, uint64_t submit_seq) {
    (void)target_vaddr;
    (void)parent_vaddr;
    (void)head_ptr;
    (void)submit_seq;
}

static constexpr uint32_t TargetFrames = 100;
static constexpr uint32_t FrameSleepMicros = 16000;

static constexpr uint32_t PatternAddress = 0x00200000; // 2 MiB into the 8 MiB RDRAM
static constexpr uint32_t PatternWidth = 320;
static constexpr uint32_t PatternHeight = 240;

static FILE *gLogFile = nullptr;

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
    if (gLogFile != nullptr) {
        fputs(buf, gLogFile);
        fflush(gLogFile);
    }
}

[[noreturn]] static void idle(const char *why) {
    say("%s", why);
    say("GATE_E: idling with GPU submit-done hygiene; close via PS button (never returning from main)");

    // A) Close whatever the last rendered frame left open. Only after the device
    //    was brought up: calling into the GPU driver before that is pointless.
    if (gGpuInitialized) {
        const int32_t rc = sceGnmSubmitDone();
        say("GATE_F_SUBMITDONE initial rc=0x%08X", uint32_t(rc));
    }

    // B) While the system UI is over us (PS menu / close flow) or the app is in
    //    background, keep signalling so the kernel can suspend without timing out.
    bool statusAvailable = true;
    bool away = false;
    uint32_t awayCalls = 0;
    uint32_t fallbackTicks = 0;

    for (;;) {
        SystemServiceStatusCompat status = {};
        const int32_t statusRc = sceSystemServiceGetStatusCompat(&status);
        if (statusRc != 0) {
            if (statusAvailable) {
                statusAvailable = false;
                say("GATE_F_STATUS sceSystemServiceGetStatus rc=0x%08X; using the periodic fallback", uint32_t(statusRc));
            }
        }
        else {
            statusAvailable = true;
        }

        const bool isAway = statusAvailable && (status.systemUiOverlaid || status.inBackground);
        if (isAway) {
            if (!away) {
                away = true;
                say("GATE_F_AWAY system UI overlaid=%u background=%u; signalling submitDone while away",
                    uint32_t(status.systemUiOverlaid), uint32_t(status.inBackground));
            }

            const int32_t rc = sceGnmSubmitDone();
            awayCalls++;
            if ((awayCalls <= 3) || ((awayCalls % 10) == 0)) {
                say("GATE_F_SUBMITDONE away call #%u rc=0x%08X", awayCalls, uint32_t(rc));
            }
            usleep(100000);
        }
        else {
            if (away) {
                say("GATE_F_BACK system UI gone after %u submitDone calls", awayCalls);
                away = false;
            }

            // If the status query is unusable, keep the kernel fed at ~1 Hz anyway.
            if (!statusAvailable) {
                fallbackTicks++;
                if ((fallbackTicks % 10) == 0) {
                    const int32_t rc = sceGnmSubmitDone();
                    say("GATE_F_SUBMITDONE fallback call rc=0x%08X", uint32_t(rc));
                }
            }
            usleep(100000);
        }
    }
}

static double nowSeconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return double(ts.tv_sec) + double(ts.tv_nsec) * 1e-9;
}

// ------------------------------------------------------------- synthetic N64 core

static uint8_t gRdram[8 * 1024 * 1024] __attribute__((aligned(4096)));
static uint8_t gDmem[0x1000];
static uint8_t gImem[0x1000];
static uint8_t gRomHeader[0x40];

static uint32_t gMiIntr = 0;

static uint32_t gDpcStart = 0;
static uint32_t gDpcEnd = 0;
static uint32_t gDpcCurrent = 0;
static uint32_t gDpcStatus = 0;
static uint32_t gDpcClock = 0;
static uint32_t gDpcBufBusy = 0;
static uint32_t gDpcPipeBusy = 0;
static uint32_t gDpcTmem = 0;

static uint32_t gViStatus = 0;
static uint32_t gViOrigin = 0;
static uint32_t gViWidth = 0;
static uint32_t gViIntr = 0;
static uint32_t gViVCurrentLine = 0;
static uint32_t gViTiming = 0;
static uint32_t gViVSync = 0;
static uint32_t gViHSync = 0;
static uint32_t gViLeap = 0;
static uint32_t gViHStart = 0;
static uint32_t gViVStart = 0;
static uint32_t gViVBurst = 0;
static uint32_t gViXScale = 0;
static uint32_t gViYScale = 0;

static void syntheticCheckInterrupts() {
    // No RDP/RSP work is submitted, so there is never an interrupt to service.
}

static uint16_t rgba5551(uint32_t r, uint32_t g, uint32_t b) {
    return uint16_t((((r >> 3) & 0x1F) << 11) | (((g >> 3) & 0x1F) << 6) | (((b >> 3) & 0x1F) << 1) | 0x1);
}

// Unmistakable pattern when scaled: four vertical colour bands with a vertical
// gradient, plus a white bar that slides with the frame counter.
static void writePattern(uint32_t frame) {
    uint16_t *pixels = reinterpret_cast<uint16_t *>(&gRdram[PatternAddress]);
    const uint32_t barStart = (frame * 8) % PatternWidth;

    for (uint32_t y = 0; y < PatternHeight; y++) {
        const uint32_t shade = (y * 255) / (PatternHeight - 1);
        const uint32_t sc = (shade * 32) / 256; // 0..31 for the 5-bit channels
        for (uint32_t x = 0; x < PatternWidth; x++) {
            uint32_t band = x / (PatternWidth / 4);
            uint32_t r = 0, g = 0, b = 0;
            switch (band) {
                case 0: r = sc; break;          // red
                case 1: g = sc; break;          // green
                case 2: b = sc; break;          // blue
                default: r = sc; g = sc; break; // yellow
            }
            const uint32_t barDistance = (x + PatternWidth - barStart) % PatternWidth;
            if (barDistance < 16) {
                r = 31; g = 31; b = 31;
            }
            pixels[y * PatternWidth + x] = rgba5551(r << 3, g << 3, b << 3);
        }
    }
}

int main() {
    // ------------------------------------------------------------ file logging
    gLogFile = fopen("/data/gate_log.txt", "w");
    if (gLogFile != nullptr) {
        char stamp[64] = { 0 };
        const time_t now = time(nullptr);
        struct tm localNow = {};
        localtime_r(&now, &localNow);
        strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", &localNow);
        say("=== gate_e run start %s ===", stamp);
    }

    say("================================================================");
    say("  Pokemon Stadium PS4 - Phase 6.E Gates E1+E2: RT64 Application  ");
    say("  synthetic N64 core -> VI framebuffer -> VIRenderer -> TV      ");
    say("================================================================");
    say("GATE_E_INIT file_log=%s", (gLogFile != nullptr) ? "/data/gate_log.txt" : "unavailable (klog only)");

    if (gLogFile == nullptr) {
        say("GATE_E_INIT file logging unavailable (/data not writable); continuing with klog only");
    }

    // ------------------------------------------------------- Vulkan loader hook
    PFN_vkGetInstanceProcAddr loader = reinterpret_cast<PFN_vkGetInstanceProcAddr>(&vk_icdGetInstanceProcAddr);
    RT64::SetVulkanLoaderHook(loader);
    say("GATE_E1_INIT hook ok (vk_icdGetInstanceProcAddr)");

    // --------------------------------------------------------------- core setup
    RT64::Application::Core core = {};
    core.window = nullptr; // opaque void* on Orbis
    core.HEADER = gRomHeader;
    core.RDRAM = gRdram;
    core.DMEM = gDmem;
    core.IMEM = gImem;
    core.MI_INTR_REG = &gMiIntr;
    core.DPC_START_REG = &gDpcStart;
    core.DPC_END_REG = &gDpcEnd;
    core.DPC_CURRENT_REG = &gDpcCurrent;
    core.DPC_STATUS_REG = &gDpcStatus;
    core.DPC_CLOCK_REG = &gDpcClock;
    core.DPC_BUFBUSY_REG = &gDpcBufBusy;
    core.DPC_PIPEBUSY_REG = &gDpcPipeBusy;
    core.DPC_TMEM_REG = &gDpcTmem;
    core.VI_STATUS_REG = &gViStatus;
    core.VI_ORIGIN_REG = &gViOrigin;
    core.VI_WIDTH_REG = &gViWidth;
    core.VI_INTR_REG = &gViIntr;
    core.VI_V_CURRENT_LINE_REG = &gViVCurrentLine;
    core.VI_TIMING_REG = &gViTiming;
    core.VI_V_SYNC_REG = &gViVSync;
    core.VI_H_SYNC_REG = &gViHSync;
    core.VI_LEAP_REG = &gViLeap;
    core.VI_H_START_REG = &gViHStart;
    core.VI_V_START_REG = &gViVStart;
    core.VI_V_BURST_REG = &gViVBurst;
    core.VI_X_SCALE_REG = &gViXScale;
    core.VI_Y_SCALE_REG = &gViYScale;
    core.checkInterrupts = syntheticCheckInterrupts;

    memset(gRomHeader, 0, sizeof(gRomHeader));
    memset(gDmem, 0, sizeof(gDmem));
    memset(gImem, 0, sizeof(gImem));

    // RGBA16 framebuffer, 320x240, origin off by one row (VI::fbAddress subtracts it).
    //
    // VI_H_START_REG is a PACKED register, not a pixel count: hEnd lives in bits 0-9
    // and hStart in bits 16-25 (rt64_vi.h, VI::HRegion). Writing a bare 108 there
    // decoded to hStart = 0, and VI::visible() is
    //     (status.type != VI_STATUS_TYPE_BLANK) && (hRegion.hStart > 0)
    // so RT64 reported visible=0 and State::updateScreen never enqueued a present.
    // Verified against rt64_vi.cpp on the host: hStart=108/hEnd=428 -> visible=1.
    gViStatus = 0x2 | (3u << 8); // type = 16-bit, aaMode = none, gamma disabled
    gViWidth = PatternWidth;
    gViOrigin = PatternAddress + (PatternWidth * 2);
    gViHStart = (108u << 16) | 428u; // hStart = 108 (> 0), hEnd = 428
    gViVStart = (0u << 16) | 476u;   // vStart = 0, vEnd = 476 -> height 238 + 2 = 240
    gViXScale = (0u << 16) | 1024u;  // xOffset = 0, xScale = 1024 -> scale 1.0
    gViYScale = (0u << 16) | 1024u;  // yOffset = 0, yScale = 1024 -> scale 1.0
    gViVSync = 0x20D;
    gViVCurrentLine = 0;

    writePattern(0);

    say("GATE_E1_CORE ok rdram=%u MiB dmem=%u imem=%u pattern=0x%06X %ux%u RGBA5551",
        uint32_t(sizeof(gRdram) / (1024 * 1024)), uint32_t(sizeof(gDmem)), uint32_t(sizeof(gImem)),
        PatternAddress, PatternWidth, PatternHeight);
    say("GATE_E1_CORE vi status=0x%08X origin=0x%08X width=%u hStartReg=0x%08X vStartReg=0x%08X xScaleReg=0x%08X yScaleReg=0x%08X",
        gViStatus, gViOrigin, gViWidth, gViHStart, gViVStart, gViXScale, gViYScale);

    // ------------------------------------------------------- the real Application
    RT64::ApplicationConfiguration appConfig;
    appConfig.useConfigurationFile = false;
    appConfig.detectDataPath = false;

    std::unique_ptr<RT64::Application> app = std::make_unique<RT64::Application>(core, appConfig);
    app->userConfig.graphicsAPI = RT64::UserConfiguration::GraphicsAPI::Vulkan;
    app->userConfig.filtering = RT64::UserConfiguration::Filtering::Nearest;
    app->userConfig.developerMode = false;

    say("GATE_E1_SETUP starting Application::setup (shaders + ubershaders may take a while)...");
    const double setupStart = nowSeconds();
    const RT64::Application::SetupResult setupResult = app->setup(0);
    const double setupElapsed = nowSeconds() - setupStart;

    if (setupResult != RT64::Application::SetupResult::Success) {
        say("GATE_E1_SETUP FAIL result=%d elapsed=%.3f s", int(setupResult), setupElapsed);
        idle("GATE_E1_FAIL: Application::setup did not return Success");
    }

    say("GATE_E1_SETUP ok elapsed=%.3f s api=Vulkan", setupElapsed);

    gGpuInitialized = true;
    say("GATE_F_ARMED submit-done hygiene armed (sceGnmSubmitDone on idle + while the system UI is over us)");

    const RT64::VulkanSwapChain *vulkanSwapChain = static_cast<RT64::VulkanSwapChain *>(app->swapChain.get());
    if (vulkanSwapChain == nullptr) {
        idle("GATE_E1_FAIL: Application has no swap chain");
    }

    // What RT64 derives from the synthetic VI registers: this is the size of the
    // framebuffer it will copy out of RDRAM and present.
    const RT64::VI decodedVI = app->core.decodeVI();
    const hlslpp::uint2 decodedFbSize = decodedVI.fbSize();
    say("GATE_E1_FB ok pattern at 0x%06X; VI origin=0x%06X fbAddress=0x%06X fbSize=%ux%u siz=%u visible=%u",
        PatternAddress, unsigned(decodedVI.origin), unsigned(decodedVI.fbAddress()),
        uint32_t(decodedFbSize.x), uint32_t(decodedFbSize.y),
        uint32_t(decodedVI.fbSiz()), uint32_t(decodedVI.visible()));
    say("GATE_E1_FB decoded type=%u hStart=%u hEnd=%u vStart=%u vEnd=%u xScale=%.3f yScale=%.3f gamma=%.3f",
        unsigned(decodedVI.status.type), unsigned(decodedVI.hRegion.hStart), unsigned(decodedVI.hRegion.hEnd),
        unsigned(decodedVI.vRegion.vStart), unsigned(decodedVI.vRegion.vEnd),
        decodedVI.xScaleFloat(), decodedVI.yScaleFloat(), decodedVI.gamma());

    if (!decodedVI.visible()) {
        say("GATE_E1_FB_VIS FAIL: VI decodes as not visible (State::updateScreen would enqueue no presents)");
        idle("GATE_E1_FAIL: VI not visible");
    }
    if ((decodedFbSize.x == 0) || (decodedFbSize.y == 0)) {
        say("GATE_E1_FB_VIS FAIL: VI framebuffer size decodes to %ux%u",
            uint32_t(decodedFbSize.x), uint32_t(decodedFbSize.y));
        idle("GATE_E1_FAIL: VI framebuffer has no size");
    }
    say("GATE_E1_FB_VIS ok visible=1 fbSize=%ux%u (a present will be queued on every frame whose storage hash changes)",
        uint32_t(decodedFbSize.x), uint32_t(decodedFbSize.y));

    // ---------------------------------------------------------- frame loop (E2)
    const double loopStart = nowSeconds();
    uint32_t submitted = 0;
    uint64_t firstPresentId = 0;

    for (uint32_t frame = 0; frame < TargetFrames; frame++) {
        writePattern(frame);
        app->updateScreen();
        submitted++;

        if (frame == 0) {
            // Wait for the present thread to process the first present event: this
            // is the moment the VI pipeline draws the RDRAM framebuffer. waitForIdle()
            // alone can win the mutex before the thread picks the event up, so poll
            // the present counter with a deadline and then drain.
            const double deadline = nowSeconds() + 15.0;
            while ((app->presentQueue->presentId == 0) && (nowSeconds() < deadline)) {
                usleep(20000);
            }
            app->presentQueue->waitForIdle();
            firstPresentId = app->presentQueue->presentId;
            say("GATE_E1_UPDATE frame=0 updateScreen queued");
            say("GATE_E1_PRESENT presents=%llu swapchain=%ux%u pickedVkFormat=%d",
                (unsigned long long)firstPresentId, app->swapChain->getWidth(), app->swapChain->getHeight(),
                int(vulkanSwapChain->pickedSurfaceFormat.format));
            if (firstPresentId == 0) {
                idle("GATE_E1_FAIL: no present was processed after the first updateScreen");
            }
            say("GATE_E1_PASS VI framebuffer presented through RT64's PresentQueue/VIRenderer");
        }

        usleep(FrameSleepMicros);
    }

    app->presentQueue->waitForIdle();
    const double loopElapsed = nowSeconds() - loopStart;
    const uint64_t presents = app->presentQueue->presentId;
    const double fps = (loopElapsed > 0.0) ? (double(presents) / loopElapsed) : 0.0;

    say("GATE_E2_METRICS frames=%u/%u presents=%llu elapsed=%.3f s fps=%.2f",
        submitted, TargetFrames, (unsigned long long)presents, loopElapsed, fps);
    say("GATE_E2_METRICS swapchain=%ux%u images=%u pattern=%ux%u RGBA16 (4 bands + moving bar)",
        app->swapChain->getWidth(), app->swapChain->getHeight(), app->swapChain->getTextureCount(),
        PatternWidth, PatternHeight);

    if (presents == 0) {
        idle("GATE_E2_FAIL: the present queue processed no frames");
    }
    if (presents < (submitted / 2)) {
        say("GATE_E2_WARN only %llu presents for %u updateScreen calls (present thread lapping or VI storage not changing)",
            (unsigned long long)presents, submitted);
    }

    say("GATE_E2_PASS %llu presents in %.3f s", (unsigned long long)presents, loopElapsed);
    idle("GATE_E2 done");
}
