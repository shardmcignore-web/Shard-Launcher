#include "auth.hpp"
#include "launch_config.hpp"
#include "mod_manager.hpp"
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

        const auto local = mc::create_local_session("ShardPlayer");
        std::cout << "\nAuth [" << mc::auth_provider_name(local.provider) << "]: "
                  << local.username << " (" << local.uuid << ")\n";

        mc::AccountSession ely;
        ely.provider = mc::AuthProvider::ElyBy;
        ely.username = "ShardPlayer";
        std::cout << "Auth [" << mc::auth_provider_name(ely.provider) << "] flag: "
                  << mc::build_auth_jvm_flag(ely, "libs/authlib-injector.jar") << '\n';

        std::cout << "Auth [" << mc::auth_provider_name(mc::AuthProvider::Microsoft)
                  << "]: ready for OAuth2 Device Code\n";

        const mc::LaunchConfig perf{6, mc::PowerMode::Performance};
        print_flags("Performance Mode (6 GB on 16 GB system)", mc::build_jvm_args(perf, 16));

        const mc::LaunchConfig batt{8, mc::PowerMode::Battery};
        print_flags("Battery Mode (8 GB requested on 8 GB system)", mc::build_jvm_args(batt, 8));

        // Load Shard Client mods from config/mods.json
        const auto mods = mc::load_mods_config("config/mods.json");
        int enabled_count = 0;
        std::cout << "\nShard Client Mods (for MC " << latest.id << "):\n";
        for (const auto& mod : mods) {
            if (mod.enabled) {
                ++enabled_count;
                std::cout << "  [ON]  " << mod.name << " -> "
                          << mc::build_modrinth_versions_url(mod.slug, latest.id) << '\n';
            }
        }
        std::cout << "Total enabled mods: " << enabled_count << " / " << mods.size() << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        curl_global_cleanup();
        return 1;
    }
    curl_global_cleanup();
    return 0;
}
