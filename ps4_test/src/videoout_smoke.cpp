#include <orbis/VideoOut.h>
#include <orbis/libkernel.h>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <limits>

namespace {

constexpr std::size_t kBufferCount = 2;
constexpr std::size_t kDirectMemoryAlignment = 0x200000;
constexpr int32_t kDirectMemoryType = 3;
constexpr int32_t kDirectMemoryProtection = 0x33;
constexpr uint32_t kSamplePixelFormat = 0x80000000u;
constexpr uint32_t kSamplePixelTag = 0x80000000u;
static_assert(sizeof(std::size_t) >= sizeof(uint64_t));

struct VideoOutState {
    VideoOutState() = default;
    VideoOutState(const VideoOutState &) = delete;
    VideoOutState &operator=(const VideoOutState &) = delete;
    VideoOutState(VideoOutState &&) = delete;
    VideoOutState &operator=(VideoOutState &&) = delete;

    int32_t video_handle = -1;
    OrbisKernelEqueue flip_queue = 0;
    bool flip_queue_created = false;
    bool buffers_registered = false;
    off_t direct_memory_offset = 0;
    std::size_t direct_memory_size = 0;
    void *video_memory = nullptr;
    bool direct_memory_allocated = false;
    bool video_memory_mapped = false;
    OrbisVideoOutBufferAttribute buffer_attribute{};
};

void report_result(const char *api, int32_t result) {
    std::printf("[videoout-smoke] %s failed: 0x%08x\n",
                api, static_cast<unsigned>(result));
}

[[noreturn]] void wait_forever() {
    for (;;) {
    }
}

void cleanup(VideoOutState &state) {
    if (state.buffers_registered && state.video_handle >= 0) {
        const int32_t result = sceVideoOutUnregisterBuffers(state.video_handle, 0);
        if (result != 0) {
            report_result("sceVideoOutUnregisterBuffers", result);
        }
        state.buffers_registered = false;
    }

    if (state.flip_queue_created) {
        const int32_t result = sceKernelDeleteEqueue(state.flip_queue);
        if (result != 0) {
            report_result("sceKernelDeleteEqueue", result);
        }
        state.flip_queue_created = false;
    }

    if (state.video_handle >= 0) {
        const int32_t result = sceVideoOutClose(state.video_handle);
        if (result != 0) {
            report_result("sceVideoOutClose", result);
        }
        state.video_handle = -1;
    }

    if (state.video_memory_mapped) {
        const int32_t result = sceKernelMunmap(state.video_memory, state.direct_memory_size);
        if (result != 0) {
            report_result("sceKernelMunmap", result);
        }
        state.video_memory_mapped = false;
        state.video_memory = nullptr;
    }

    if (state.direct_memory_allocated) {
        const int32_t result =
            sceKernelReleaseDirectMemory(state.direct_memory_offset, state.direct_memory_size);
        if (result != 0) {
            report_result("sceKernelReleaseDirectMemory", result);
        }
        state.direct_memory_allocated = false;
    }
}

bool initialize(VideoOutState &state,
                OrbisVideoOutResolutionStatus &resolution,
                std::size_t &frame_size,
                std::size_t &row_size,
                void *(&buffers)[kBufferCount]) {
    state.video_handle = sceVideoOutOpen(
        ORBIS_VIDEO_USER_MAIN, ORBIS_VIDEO_OUT_BUS_MAIN, 0, nullptr);
    if (state.video_handle < 0) {
        report_result("sceVideoOutOpen", state.video_handle);
        state.video_handle = -1;
        return false;
    }
    std::puts("[videoout-smoke] VideoOut opened");

    int32_t result = sceVideoOutGetResolutionStatus(state.video_handle, &resolution);
    if (result != 0) {
        report_result("sceVideoOutGetResolutionStatus", result);
        return false;
    }
    if (resolution.width == 0 || resolution.height == 0) {
        std::puts("[videoout-smoke] VideoOut returned an empty resolution");
        return false;
    }
    if (static_cast<uint64_t>(resolution.width) * 9 !=
        static_cast<uint64_t>(resolution.height) * 16) {
        std::puts("[videoout-smoke] only the sample's 16:9 aspect ratio is supported");
        return false;
    }
    std::printf("[videoout-smoke] resolution: %u x %u\n",
                resolution.width, resolution.height);

    result = sceKernelCreateEqueue(&state.flip_queue, "videoout smoke flip queue");
    if (result != 0) {
        report_result("sceKernelCreateEqueue", result);
        return false;
    }
    state.flip_queue_created = true;

    result = sceVideoOutAddFlipEvent(state.flip_queue, state.video_handle, nullptr);
    if (result != 0) {
        report_result("sceVideoOutAddFlipEvent", result);
        return false;
    }

    const std::size_t max_size = std::numeric_limits<std::size_t>::max();
    row_size = static_cast<std::size_t>(resolution.width) * sizeof(uint32_t);
    if (resolution.height > max_size / row_size) {
        std::puts("[videoout-smoke] resolution overflows the frame size");
        return false;
    }
    frame_size = row_size * static_cast<std::size_t>(resolution.height);
    if (frame_size > max_size / kBufferCount) {
        std::puts("[videoout-smoke] two frame buffers exceed addressable memory");
        return false;
    }

    const std::size_t required_size = frame_size * kBufferCount;
    if (required_size > max_size - (kDirectMemoryAlignment - 1)) {
        std::puts("[videoout-smoke] aligned allocation size overflows");
        return false;
    }
    state.direct_memory_size =
        ((required_size + kDirectMemoryAlignment - 1) / kDirectMemoryAlignment) *
        kDirectMemoryAlignment;

    result = sceKernelAllocateDirectMemory(
        0,
        sceKernelGetDirectMemorySize(),
        state.direct_memory_size,
        kDirectMemoryAlignment,
        kDirectMemoryType,
        &state.direct_memory_offset);
    if (result != 0) {
        report_result("sceKernelAllocateDirectMemory", result);
        return false;
    }
    state.direct_memory_allocated = true;
    std::printf("[videoout-smoke] direct memory allocated: %zu bytes\n",
                state.direct_memory_size);

    result = sceKernelMapDirectMemory(
        &state.video_memory,
        state.direct_memory_size,
        kDirectMemoryProtection,
        0,
        state.direct_memory_offset,
        kDirectMemoryAlignment);
    if (result != 0) {
        report_result("sceKernelMapDirectMemory", result);
        return false;
    }
    state.video_memory_mapped = true;
    std::puts("[videoout-smoke] direct memory mapped");

    auto *memory = static_cast<uint8_t *>(state.video_memory);
    buffers[0] = memory;
    buffers[1] = memory + frame_size;

    const uint32_t blue_pixel = kSamplePixelTag | 0x000000ffu;
    for (std::size_t buffer_index = 0; buffer_index < kBufferCount; ++buffer_index) {
        auto *buffer = static_cast<uint8_t *>(buffers[buffer_index]);
        for (uint32_t y = 0; y < resolution.height; ++y) {
            auto *row = reinterpret_cast<uint32_t *>(
                buffer + static_cast<std::size_t>(y) * row_size);
            for (uint32_t x = 0; x < resolution.width; ++x) {
                row[x] = blue_pixel;
            }
        }
    }
    std::puts("[videoout-smoke] both buffers filled with sample-encoded blue");

    sceVideoOutSetBufferAttribute(
        &state.buffer_attribute,
        kSamplePixelFormat,
        ORBIS_VIDEO_OUT_TILING_MODE_LINEAR,
        ORBIS_VIDEO_OUT_ASPECT_RATIO_16_9,
        resolution.width,
        resolution.height,
        resolution.width);

    result = sceVideoOutRegisterBuffers(
        state.video_handle,
        0,
        buffers,
        static_cast<int32_t>(kBufferCount),
        &state.buffer_attribute);
    if (result != 0) {
        report_result("sceVideoOutRegisterBuffers", result);
        return false;
    }
    state.buffers_registered = true;
    std::puts("[videoout-smoke] two scanout buffers registered");

    result = sceVideoOutSetFlipRate(state.video_handle, ORBIS_VIDEO_OUT_FLIP_60HZ);
    if (result != 0) {
        report_result("sceVideoOutSetFlipRate", result);
        return false;
    }

    return true;
}

bool wait_for_flip(VideoOutState &state, int64_t flip_argument) {
    for (;;) {
        OrbisVideoOutFlipStatus status{};
        int32_t result = sceVideoOutGetFlipStatus(state.video_handle, &status);
        if (result != 0) {
            report_result("sceVideoOutGetFlipStatus", result);
            return false;
        }
        if (status.flipArg == flip_argument) {
            return true;
        }

        OrbisKernelEvent event{};
        int32_t event_count = 0;
        result = sceKernelWaitEqueue(
            state.flip_queue, &event, 1, &event_count, nullptr);
        if (result != 0) {
            report_result("sceKernelWaitEqueue", result);
            return false;
        }
        if (event_count <= 0) {
            std::puts("[videoout-smoke] flip queue returned without an event");
            return false;
        }
    }
}

[[noreturn]] void stop_after_failure(VideoOutState &state) {
    cleanup(state);
    std::puts("[videoout-smoke] setup/presentation failed; process remains resident");
    wait_forever();
}

} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::puts("[videoout-smoke] starting CPU scanout test");

    VideoOutState state;
    OrbisVideoOutResolutionStatus resolution{};
    std::size_t frame_size = 0;
    std::size_t row_size = 0;
    void *buffers[kBufferCount]{};

    if (!initialize(state, resolution, frame_size, row_size, buffers)) {
        stop_after_failure(state);
    }

    std::puts("[videoout-smoke] submitting blue frames; close the title from the PS4 menu");
    OrbisVideoOutFlipStatus initial_flip_status{};
    const int32_t status_result =
        sceVideoOutGetFlipStatus(state.video_handle, &initial_flip_status);
    if (status_result != 0) {
        report_result("sceVideoOutGetFlipStatus", status_result);
        stop_after_failure(state);
    }

    int32_t buffer_index = 0;
    constexpr int64_t max_flip_argument = std::numeric_limits<int64_t>::max();
    constexpr int64_t min_flip_argument = std::numeric_limits<int64_t>::min();
    int64_t flip_argument = initial_flip_status.flipArg == max_flip_argument
        ? min_flip_argument
        : initial_flip_status.flipArg + 1;
    for (;;) {
        const int32_t result = sceVideoOutSubmitFlip(
            state.video_handle,
            buffer_index,
            ORBIS_VIDEO_OUT_FLIP_VSYNC,
            flip_argument);
        if (result != 0) {
            report_result("sceVideoOutSubmitFlip", result);
            stop_after_failure(state);
        }
        if (!wait_for_flip(state, flip_argument)) {
            stop_after_failure(state);
        }

        buffer_index = (buffer_index + 1) % static_cast<int32_t>(kBufferCount);
        flip_argument = flip_argument == max_flip_argument
            ? min_flip_argument
            : flip_argument + 1;
    }
}
