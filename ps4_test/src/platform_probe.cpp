#include <fcntl.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#include <orbis/AudioOut.h>
#include <orbis/GnmDriver.h>
#include <orbis/Pad.h>
#include <orbis/VideoOut.h>

#include <cstring>

namespace {

pthread_mutex_t counter_mutex = PTHREAD_MUTEX_INITIALIZER;
int counter = 0;

int32_t (*volatile pad_init_api)(void) = &scePadInit;
int32_t (*volatile audio_init_api)(void) = &sceAudioOutInit;
int32_t (*volatile video_open_api)(OrbisUserServiceUserId, int32_t, int32_t, const void *) =
    &sceVideoOutOpen;
int32_t (*volatile gnm_submit_done_api)(void) = &sceGnmSubmitDone;

void *increment_counter(void *) {
    if (pthread_mutex_lock(&counter_mutex) != 0) {
        return nullptr;
    }
    ++counter;
    pthread_mutex_unlock(&counter_mutex);
    return nullptr;
}

bool probe_file(const char *path) {
    constexpr char payload[] = "OpenOrbis platform probe";
    const int output = open(path, O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (output < 0) {
        return false;
    }

    const bool wrote_all = write(output, payload, sizeof(payload)) == sizeof(payload);
    const bool closed_output = close(output) == 0;
    const int input = open(path, O_RDONLY);
    if (!wrote_all || !closed_output || input < 0) {
        unlink(path);
        return false;
    }

    char buffer[sizeof(payload)] = {};
    const bool read_all = read(input, buffer, sizeof(buffer)) == sizeof(buffer);
    const bool closed_input = close(input) == 0;
    const bool removed = unlink(path) == 0;
    return read_all && closed_input && removed &&
           std::memcmp(buffer, payload, sizeof(payload)) == 0;
}

bool probe_timing_and_threading() {
    timespec start{};
    timespec delay{0, 1000000};
    timespec finish{};
    timespec resolution{};
    if (clock_gettime(CLOCK_MONOTONIC, &start) != 0 ||
        clock_getres(CLOCK_MONOTONIC, &resolution) != 0 ||
        resolution.tv_sec < 0 || resolution.tv_nsec <= 0 ||
        nanosleep(&delay, nullptr) != 0) {
        return false;
    }

    pthread_t thread{};
    if (pthread_create(&thread, nullptr, increment_counter, nullptr) != 0 ||
        pthread_join(thread, nullptr) != 0 ||
        clock_gettime(CLOCK_MONOTONIC, &finish) != 0) {
        return false;
    }

    const int64_t elapsed_ns =
        (static_cast<int64_t>(finish.tv_sec) - static_cast<int64_t>(start.tv_sec)) *
            1000000000LL +
        static_cast<int64_t>(finish.tv_nsec) - static_cast<int64_t>(start.tv_nsec);
    return elapsed_ns >= 1000000LL && counter == 1;
}

}

int main(int argc, char **argv) {
    if (!pad_init_api || !audio_init_api || !video_open_api || !gnm_submit_done_api) {
        return 1;
    }
    if (!probe_timing_and_threading()) {
        return 2;
    }
    if (argc > 1 && !probe_file(argv[1])) {
        return 3;
    }
    return 0;
}
