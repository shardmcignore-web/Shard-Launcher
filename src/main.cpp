#include "version_manifest.hpp"

#include <curl/curl.h>
#include <iostream>

int main() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
    try {
        const mc::VersionInfo latest = mc::fetch_latest_release();
        std::cout << "Latest Minecraft Release: " << latest.id << '\n'
                  << "Type: " << latest.type << '\n'
                  << "Manifest URL: " << latest.url << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        curl_global_cleanup();
        return 1;
    }
    curl_global_cleanup();
    return 0;
}
