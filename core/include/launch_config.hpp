#pragma once
#include <array>
#include <string>
#include <vector>

namespace mc {

enum class PowerMode {
    Performance,
    Battery
};

inline constexpr std::array<int, 10> kRamPresetsGb = {
    2, 3, 4, 5, 6, 7, 8, 9, 12, 16
};

struct LaunchConfig {
    int ram_gb = 4;
    PowerMode power_mode = PowerMode::Performance;
};

// Keeps chosen RAM inside safe limits (leaving memory for the OS).
int clamp_safe_ram_gb(int requested_gb, int total_system_ram_gb);

// Generates JVM flags for either Performance Mode or Battery Mode.
std::vector<std::string> build_jvm_args(const LaunchConfig& config, int total_system_ram_gb);

} // namespace mc
