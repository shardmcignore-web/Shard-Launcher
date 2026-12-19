#include "launch_config.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace mc {

int clamp_safe_ram_gb(int requested_gb, int total_system_ram_gb) {
    // Keep at least 2 GB free for Windows/Android/Linux when possible.
    const int safe_max = std::max(1, total_system_ram_gb - 2);
    const int min_ram = std::min(2, safe_max);
    return std::clamp(requested_gb, min_ram, safe_max);
}

std::vector<std::string> build_jvm_args(const LaunchConfig& config, int total_system_ram_gb) {
    const int ram_gb = clamp_safe_ram_gb(config.ram_gb, total_system_ram_gb);
    const std::string max_heap = "-Xmx" + std::to_string(ram_gb) + "G";

    if (config.power_mode == PowerMode::Performance) {
        return {
            "-Xms" + std::to_string(ram_gb) + "G",
            max_heap,
            "-XX:+UseG1GC",
            "-XX:+ParallelRefProcEnabled",
            "-XX:MaxGCPauseMillis=200",
            "-XX:+UnlockExperimentalVMOptions",
            "-XX:+DisableExplicitGC",
            "-XX:+AlwaysPreTouch"
        };
    }

    // Battery Mode: smaller starting heap and fewer background GC threads.
    return {
        "-Xms512M",
        max_heap,
        "-XX:+UseG1GC",
        "-XX:ParallelGCThreads=2",
        "-XX:ConcGCThreads=1",
        "-XX:MaxGCPauseMillis=100"
    };
}

} // namespace mc
