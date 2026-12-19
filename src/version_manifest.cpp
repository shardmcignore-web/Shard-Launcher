#include "version_manifest.hpp"

#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>

namespace {

size_t write_callback(void* contents, size_t size, size_t nmemb, void* userp) {
    auto* buffer = static_cast<std::string*>(userp);
    buffer->append(static_cast<char*>(contents), size * nmemb);
    return size * nmemb;
}

std::string http_get(const std::string& url) {
    CURL* curl = curl_easy_init();
    if (!curl) {
        throw std::runtime_error("Failed to initialize libcurl");
    }

    std::string response;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "ShardLauncher/0.1");

    CURLcode res = curl_easy_perform(curl);
    long status_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        throw std::runtime_error(std::string("HTTP request failed: ") + curl_easy_strerror(res));
    }
    if (status_code < 200 || status_code >= 300) {
        throw std::runtime_error("Unexpected HTTP status: " + std::to_string(status_code));
    }
    return response;
}

} // namespace

namespace mc {

VersionInfo fetch_latest_release() {
    constexpr const char* kManifestUrl =
        "https://launchermeta.mojang.com/mc/game/version_manifest_v2.json";

    const std::string body = http_get(kManifestUrl);
    const auto json = nlohmann::json::parse(body);

    const std::string latest_id = json.at("latest").at("release").get<std::string>();
    for (const auto& entry : json.at("versions")) {
        if (entry.at("id").get<std::string>() == latest_id) {
            return VersionInfo{
                entry.at("id").get<std::string>(),
                entry.at("type").get<std::string>(),
                entry.at("url").get<std::string>()
            };
        }
    }
    throw std::runtime_error("Latest release not found in manifest: " + latest_id);
}

} // namespace mc
