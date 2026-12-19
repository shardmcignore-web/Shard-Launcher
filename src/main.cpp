#include "launch_config.hpp"
#include "version_manifest.hpp"

#include <curl/curl.h>
#include <iostream>

static void print_flags(const char* label, const std::vector<std::string>& args) {
    std::cout << '\n' << label << ":\n";
    for (const auto& arg : args) {
        std::cout << "  " << arg << '\n';
    }
}

int main() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
    try {
        const mc::VersionInfo latest = mc::fetch_latest_release();
        std::cout << "=== Shard Launcher Core ===\n";
        std::cout << "Latest Minecraft Release: " << latest.id << '\n'
                  << "Type: " << latest.type << '\n';

        std::cout << "RAM Presets (GB):";
        for (int preset : mc::kRamPresetsGb) {
            std::cout << ' ' << preset;
        }
        std::cout << '\n';

        // Test Performance Mode (6 GB chosen on a 16 GB PC)
        const mc::LaunchConfig perf{6, mc::PowerMode::Performance};
        print_flags("Performance Mode (6 GB on 16 GB system)", mc::build_jvm_args(perf, 16));

        // Test Battery Mode (8 GB requested on an 8 GB device -> safely clamped to 6 GB)
        const mc::LaunchConfig batt{8, mc::PowerMode::Battery};
        print_flags("Battery Mode (8 GB requested on 8 GB system)", mc::build_jvm_args(batt, 8));
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        curl_global_cleanup();
        return 1;
    }
    curl_global_cleanup();
    return 0;
}
