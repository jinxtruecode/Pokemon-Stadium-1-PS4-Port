#include <array>
#include <cerrno>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fcntl.h>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <unistd.h>
#include <stdlib.h>

#include <time.h>

#include "ultramodern/platform/ps4_filesystem.hpp"
#include "ultramodern/platform/ps4_pcm.hpp"
#include "input_mapping.hpp"

namespace {
bool check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAILED: %s\n", message);
    }
    return condition;
}
}

int main() {
    using ultramodern::platform::ps4::resolve_resource_path;

    bool passed = true;
    passed &= check(
        resolve_resource_path("assets/icon0.png") ==
            std::filesystem::path{"/app0/assets/icon0.png"},
        "resource path is rooted at /app0");
    try {
        (void)resolve_resource_path("../outside");
        passed &= check(false, "resource path rejects parent traversal");
    } catch (const std::invalid_argument&) {
    }
    try {
        (void)resolve_resource_path("/etc/passwd");
        passed &= check(false, "resource path rejects absolute paths");
    } catch (const std::invalid_argument&) {
    }

    const std::array<int16_t, 2> n64_frame{123, -456};
    std::array<int16_t, 2> ps4_frame{};
    ultramodern::platform::ps4::reorder_n64_stereo_frame(
        n64_frame.data(), ps4_frame.data());
    passed &= check(ps4_frame[0] == -456 && ps4_frame[1] == 123,
                    "N64 right-left samples are reordered to left-right");

    using ultramodern::platform::ps4::PadInputState;
    using ultramodern::platform::ps4::PadSource;
    using ultramodern::platform::ps4::detail::map_pad_input;

    const auto src = [](PadSource source) {
        return 1ull << static_cast<uint8_t>(source);
    };

    // Start from the shipped PS4 -> N64 defaults so the expectations below are
    // independent of any earlier binding edits in the same process.
    ultramodern::platform::ps4::reset_pad_bindings();

    PadInputState pad{};
    pad.left_x = 128;
    pad.left_y = 128;
    pad.sources = src(PadSource::Cross) | src(PadSource::Circle) |
                  src(PadSource::Options) | src(PadSource::DpadUp) |
                  src(PadSource::DpadLeft) | src(PadSource::L1);
    auto mapped = map_pad_input(pad, 0);
    passed &= check((mapped.buttons & 0x8000) != 0 &&
                        (mapped.buttons & 0x4000) != 0 &&
                        (mapped.buttons & 0x1000) != 0 &&
                        (mapped.buttons & 0x0020) != 0,
                    "PS4 face, start and shoulder mappings");
    passed &= check((mapped.buttons & 0x0800) != 0 &&  // D-up
                        (mapped.buttons & 0x0200) != 0 &&  // D-left
                        (mapped.buttons & (0x0400 | 0x0100)) == 0,
                    "D-pad maps to the N64 D-pad (menus)");
    passed &= check((mapped.buttons & (0x0008 | 0x0004 | 0x0002 | 0x0001)) == 0,
                    "D-pad does not set the C buttons");
    passed &= check(mapped.stick_x == 0.0f && mapped.stick_y == 0.0f,
                    "centered stick stays inside the deadzone");

    // Left stick full right: normalized; no C buttons unless the right stick
    // moves (it is the default C-button source).
    pad = {};
    pad.left_x = 255;
    pad.left_y = 128;
    pad.sources = src(PadSource::L2);
    mapped = map_pad_input(pad, 0);
    passed &= check(mapped.stick_x > 0.9f && mapped.stick_y == 0.0f,
                    "left stick is normalized with the existing deadzone");
    passed &= check((mapped.buttons & 0x2000) != 0,
                    "L2 binds to Z by default");
    passed &= check(ultramodern::platform::ps4::analog_trigger_pressed(128) &&
                        !ultramodern::platform::ps4::analog_trigger_pressed(127),
                    "analog trigger uses a half-press threshold");

    // Left stick at a quarter tilt gives a partial analog value (no saturation).
    PadInputState left_partial{};
    left_partial.left_x = 191;  // ~25% right
    left_partial.left_y = 128;
    mapped = map_pad_input(left_partial, 0);
    passed &= check(mapped.stick_x > 0.15f && mapped.stick_x < 0.45f &&
                        mapped.stick_y == 0.0f,
                    "left stick quarter tilt gives a partial analog value");

    // Right stick -> the four digital C buttons (used in battle to pick moves).
    // Orbis convention: y byte 0 = up, 255 = down; x byte 0 = left, 255 = right.
    PadInputState right_c{};
    right_c.left_x = 128;
    right_c.left_y = 128;
    ultramodern::platform::ps4::add_right_stick_directions(right_c, 128, 0);
    passed &= check((map_pad_input(right_c, 0).buttons & 0x0008) != 0,
                    "right stick up sets C-up");
    right_c.sources = 0;
    ultramodern::platform::ps4::add_right_stick_directions(right_c, 128, 64);
    passed &= check((map_pad_input(right_c, 0).buttons & 0x0008) != 0,
                    "right stick quarter up still sets C-up");
    right_c.sources = 0;
    ultramodern::platform::ps4::add_right_stick_directions(right_c, 128, 118);
    passed &= check((map_pad_input(right_c, 0).buttons &
                     (0x0008 | 0x0004 | 0x0002 | 0x0001)) == 0,
                    "right stick near rest sets no C button");
    right_c.sources = 0;
    ultramodern::platform::ps4::add_right_stick_directions(right_c, 128, 255);
    passed &= check((map_pad_input(right_c, 0).buttons & 0x0004) != 0,
                    "right stick down sets C-down");
    right_c.sources = 0;
    ultramodern::platform::ps4::add_right_stick_directions(right_c, 0, 128);
    passed &= check((map_pad_input(right_c, 0).buttons & 0x0002) != 0,
                    "right stick left sets C-left");
    right_c.sources = 0;
    ultramodern::platform::ps4::add_right_stick_directions(right_c, 255, 128);
    passed &= check((map_pad_input(right_c, 0).buttons & 0x0001) != 0,
                    "right stick right sets C-right");

    // Rebinding: swap A onto CIRCLE and confirm Z's second slot is honoured.
    using ultramodern::platform::ps4::PadN64Button;
    ultramodern::platform::ps4::PadBinding circle_binding{};
    circle_binding.source = static_cast<uint8_t>(PadSource::Circle);
    ultramodern::platform::ps4::set_pad_binding(1, PadN64Button::A, 0, circle_binding);
    PadInputState remap{};
    remap.left_x = 128;
    remap.left_y = 128;
    remap.sources = src(PadSource::Circle);
    passed &= check((map_pad_input(remap, 1).buttons & 0x8000) != 0,
                    "remapped A follows the configured source (P2)");
    // Perfil por jogador: remapear P2 nao pode mudar P1.
    passed &= check((map_pad_input(remap, 0).buttons & 0x8000) == 0,
                    "P2 remap does not leak into P1");
    ultramodern::platform::ps4::reset_pad_bindings();
    passed &= check((map_pad_input(remap, 1).buttons & 0x8000) == 0,
                    "reset restores the default A binding");
    passed &= check((map_pad_input(remap, 0).buttons & 0x8000) == 0,
                    "reset restores the default A binding (P1)");

    std::array<char, 64> directory_template{};
    const std::string pattern =
        (std::filesystem::temp_directory_path() / "ps4-services-XXXXXX").string();
    std::memcpy(directory_template.data(), pattern.c_str(), pattern.size() + 1);
    char* directory_name = mkdtemp(directory_template.data());
    passed &= check(directory_name != nullptr, "create a unique filesystem test directory");
    if (directory_name == nullptr) {
        return 1;
    }

    const std::filesystem::path file_path =
        std::filesystem::path{directory_name} / "probe.bin";
    const int write_fd = open(file_path.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
    passed &= check(write_fd >= 0, "open a new writable file");
    if (write_fd >= 0) {
        constexpr char payload[] = "filesystem probe";
        const ssize_t written = write(write_fd, payload, sizeof(payload));
        passed &= check(written == static_cast<ssize_t>(sizeof(payload)),
                        "write file contents");
        passed &= check(close(write_fd) == 0, "close the written file");
    }

    const int read_fd = open(file_path.c_str(), O_RDONLY);
    passed &= check(read_fd >= 0, "open an existing file for reading");
    if (read_fd >= 0) {
        std::array<char, 32> content{};
        const ssize_t bytes_read = read(read_fd, content.data(), content.size());
        passed &= check(bytes_read == 17 && std::strcmp(content.data(), "filesystem probe") == 0,
                        "read back file contents");
        passed &= check(close(read_fd) == 0, "close the read file");
    }

    errno = 0;
    const int invalid_fd = open((file_path.parent_path() / "missing").c_str(), O_RDONLY);
    passed &= check(invalid_fd == -1 && errno == ENOENT,
                    "report a missing path as an error");

    timespec before{};
    timespec requested{0, 5'000'000};
    timespec after{};
    passed &= check(clock_gettime(CLOCK_MONOTONIC, &before) == 0,
                    "read the monotonic clock");
    passed &= check(nanosleep(&requested, nullptr) == 0, "sleep for a monotonic interval");
    passed &= check(clock_gettime(CLOCK_MONOTONIC, &after) == 0,
                    "read the monotonic clock after sleeping");
    const int64_t elapsed_ns =
        (static_cast<int64_t>(after.tv_sec) - static_cast<int64_t>(before.tv_sec)) *
            1'000'000'000LL +
        static_cast<int64_t>(after.tv_nsec) - static_cast<int64_t>(before.tv_nsec);
    passed &= check(elapsed_ns >= 4'000'000LL, "monotonic interval includes requested sleep");
    passed &= check(elapsed_ns < 1'000'000'000LL, "monotonic interval remains bounded");
    const int64_t elapsed_us = elapsed_ns / 1'000;
    const int64_t elapsed_ms = elapsed_ns / 1'000'000;
    passed &= check(elapsed_us >= 4'000 && elapsed_ms >= 4,
                    "microsecond and millisecond conversions preserve the interval");

    std::mutex mutex;
    std::condition_variable changed;
    bool finished = false;
    int shared_value = 0;
    std::thread worker([&] {
        {
            std::lock_guard lock{mutex};
            shared_value = 42;
            finished = true;
        }
        changed.notify_one();
    });
    {
        std::unique_lock lock{mutex};
        changed.wait(lock, [&] { return finished; });
    }
    worker.join();
    passed &= check(shared_value == 42, "thread synchronization shares data");

    std::error_code cleanup_error;
    std::filesystem::remove(file_path, cleanup_error);
    if (!cleanup_error) {
        std::filesystem::remove(directory_name, cleanup_error);
    }
    passed &= check(!cleanup_error, "remove the temporary filesystem test data");

    return passed ? 0 : 1;
}
