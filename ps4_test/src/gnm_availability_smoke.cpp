#include <orbis/GnmDriver.h>
#include <orbis/libkernel.h>

#include <cstddef>
#include <cstdio>
#include <cstring>

namespace {

constexpr std::size_t kMaxModules = 128;

void log_message(const char* message) {
    std::printf("[gnm-availability] %s\n", message);
    char debug_message[384];
    const int length =
        std::snprintf(debug_message, sizeof(debug_message), "%s\n", message);
    if (length < 0 || static_cast<std::size_t>(length) >= sizeof(debug_message)) {
        std::printf("[gnm-availability] failed to format debug message\n");
        return;
    }

    const int32_t result = sceKernelDebugOutText(0, debug_message);
    if (result != 0) {
        std::printf("[gnm-availability] sceKernelDebugOutText failed: 0x%08x\n",
                    static_cast<unsigned>(result));
    }
}

void log_module_result(const char* prefix, int32_t result) {
    char message[128];
    std::snprintf(message, sizeof(message), "%s: 0x%08x", prefix,
                  static_cast<unsigned>(result));
    log_message(message);
}

bool find_gnm_driver_module() {
    OrbisKernelModule modules[kMaxModules]{};
    std::size_t available = 0;
    const int32_t result =
        sceKernelGetModuleList(modules, kMaxModules, &available);
    if (result != 0) {
        log_module_result("sceKernelGetModuleList failed", result);
        return false;
    }

    const std::size_t count = available < kMaxModules ? available : kMaxModules;
    char count_message[128];
    std::snprintf(count_message, sizeof(count_message),
                  "module list reports %zu entries; inspecting %zu",
                  available, count);
    log_message(count_message);

    bool inspection_failed = false;
    for (std::size_t i = 0; i < count; ++i) {
        OrbisKernelModuleInfo info{};
        info.size = sizeof(info);
        const int32_t info_result = sceKernelGetModuleInfo(modules[i], &info);
        if (info_result != 0) {
            log_module_result("sceKernelGetModuleInfo failed", info_result);
            inspection_failed = true;
            continue;
        }
        if (std::strstr(info.name, "GnmDriver") != nullptr) {
            log_message(info.name);
            return true;
        }
    }

    if (inspection_failed || available > kMaxModules) {
        log_message("module list inspection was incomplete; API call skipped");
        return false;
    }

    log_message("GnmDriver module not found; API call skipped");
    return false;
}

[[noreturn]] void wait_forever() {
    for (;;) {
        const int32_t result = sceKernelUsleep(1000000);
        if (result != 0) {
            log_module_result("sceKernelUsleep failed", result);
            for (;;) {
            }
        }
    }
}

} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    log_message("main entered; mandatory imports were resolved by the loader");
    log_message("checking the loaded module list for GnmDriver");

    if (find_gnm_driver_module()) {
        log_message("sceGnmAreSubmitsAllowed call starting");
        const int32_t result = sceGnmAreSubmitsAllowed();
        log_module_result("sceGnmAreSubmitsAllowed returned", result);
        if (result == 1) {
            log_message("value 1: documented as no SubmitDone stall");
        } else if (result == 0) {
            log_message("value 0: documented as SubmitDone may stall");
        } else {
            log_message("value outside the documented 0/1 domain");
        }
    }

    log_message("entering the resident loop");
    wait_forever();
}
