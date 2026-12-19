#include "mod_manager.hpp"

#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>
#include <vector>

namespace mc {

std::vector<ModEntry> load_mods_config(const std::string& json_path) {
    std::ifstream file(json_path);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open mods config: " + json_path);
    }

    nlohmann::json root;
    file >> root;

    std::vector<ModEntry> mods;
    const auto& categories = root.at("categories");
    for (auto it = categories.begin(); it != categories.end(); ++it) {
        const std::string category_name = it.key();
        for (const auto& item : it.value()) {
            ModEntry entry;
            entry.slug = item.at("slug").get<std::string>();
            entry.name = item.at("name").get<std::string>();
            entry.category = category_name;
            entry.enabled = item.value("enabled", true);
            entry.required = item.value("required", false);
            mods.push_back(std::move(entry));
        }
    }
    return mods;
}

std::string build_modrinth_versions_url(const std::string& slug,
                                        const std::string& mc_version,
                                        const std::string& loader) {
    return "https://api.modrinth.com/v2/project/" + slug
         + "/version?loaders=%5B%22" + loader + "%22%5D"
         + "&game_versions=%5B%22" + mc_version + "%22%5D";
}

} // namespace mc
