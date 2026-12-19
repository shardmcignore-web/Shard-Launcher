#include "auth.hpp"

#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

namespace {

// Deterministic 64-bit FNV-1a hash helper (zero extra libraries needed).
uint64_t fnv1a_64(const std::string& input, uint64_t seed) {
    uint64_t hash = seed;
    for (unsigned char c : input) {
        hash ^= static_cast<uint64_t>(c);
        hash *= 1099511628211ULL;
    }
    return hash;
}

std::string make_offline_uuid(const std::string& username) {
    const std::string key = "OfflinePlayer:" + username;
    const uint64_t hi = fnv1a_64(key, 14695981039346656037ULL);
    const uint64_t lo = fnv1a_64(key + ":shard", 1099511628211ULL);

    std::ostringstream oss;
    oss << std::hex << std::setfill('0')
        << std::setw(8) << (hi >> 32) << '-'
        << std::setw(4) << ((hi >> 16) & 0xFFFF) << '-'
        << std::setw(4) << (((hi & 0x0FFF) | 0x3000)) << '-'
        << std::setw(4) << (((lo >> 48) & 0x3FFF) | 0x8000) << '-'
        << std::setw(12) << (lo & 0x0000FFFFFFFFFFFFULL);
    return oss.str();
}

} // namespace

namespace mc {

AccountSession create_local_session(const std::string& username,
                                    const std::string& skin_url,
                                    const std::string& cape_url) {
    AccountSession session;
    session.provider = AuthProvider::Local;
    session.username = username;
    session.uuid = make_offline_uuid(username);
    session.access_token = "0";
    session.skin_url = skin_url;
    session.cape_url = cape_url;
    return session;
}

std::string auth_provider_name(AuthProvider provider) {
    switch (provider) {
        case AuthProvider::Local:     return "Local (Offline)";
        case AuthProvider::ElyBy:     return "Ely.by";
        case AuthProvider::Microsoft: return "Microsoft";
    }
    return "Unknown";
}

std::string build_auth_jvm_flag(const AccountSession& session,
                                const std::string& injector_jar_path) {
    if (session.provider != AuthProvider::ElyBy || injector_jar_path.empty()) {
        return "";
    }
    const std::string server = session.authlib_injector_url.empty()
        ? "ely.by"
        : session.authlib_injector_url;
    return "-javaagent:" + injector_jar_path + "=" + server;
}

} // namespace mc
