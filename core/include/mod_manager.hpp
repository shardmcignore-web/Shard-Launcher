#pragma once
#include <string>
#include <vector>

namespace mc {

struct ModEntry {
    std::string slug;
    std::string name;
    std::string category;
    bool enabled = true;
    bool required = false;
};

// Loads all mods and their ON/OFF switches from config/mods.json.
std::vector<ModEntry> load_mods_config(const std::string& json_path);

// Builds the Modrinth API URL to fetch compatible Fabric versions for a mod.
std::string build_modrinth_versions_url(const std::string& slug,
                                        const std::string& mc_version,
                                        const std::string& loader = "fabric");

} // namespace mc
