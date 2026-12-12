#include <filesystem>

#include "ultramodern/platform/ps4.hpp"
#include "ultramodern/platform/ps4_filesystem.hpp"
#include "ultramodern/platform/ps4_pcm.hpp"
#include "ultramodern/platform/ps4_savedata.hpp"

int main() {
    const auto audio = ultramodern::platform::ps4::audio_callbacks();
    const auto input = ultramodern::platform::ps4::input_callbacks();
    const auto resource = ultramodern::platform::ps4::resolve_resource_path(
        "assets/icon0.png");
    ultramodern::platform::ps4::SaveDataMount save_data;

    return audio.queue_samples != nullptr &&
                   audio.get_frames_remaining != nullptr &&
                   audio.set_frequency != nullptr &&
                   input.poll_input != nullptr &&
                   input.get_input != nullptr &&
                   input.set_rumble != nullptr &&
                   input.get_connected_device_info != nullptr &&
                   resource == std::filesystem::path{"/app0/assets/icon0.png"} &&
                   !save_data.is_mounted()
               ? 0
               : 1;
}
