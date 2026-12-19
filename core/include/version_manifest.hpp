#pragma once
#include <string>

namespace mc {

struct VersionInfo {
    std::string id;
    std::string type;
    std::string url;
};

// Fetches Mojang's version_manifest_v2.json and returns the latest release.
VersionInfo fetch_latest_release();

} // namespace mc
