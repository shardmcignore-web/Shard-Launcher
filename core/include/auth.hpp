#pragma once
#include <string>

namespace mc {

enum class AuthProvider {
    Local,
    ElyBy,
    Microsoft
};

struct AccountSession {
    AuthProvider provider = AuthProvider::Local;
    std::string username;
    std::string uuid;
    std::string access_token;
    std::string skin_url;
    std::string cape_url;
    std::string authlib_injector_url; // Set automatically for Ely.by
};

// Creates an offline/local account session with a deterministic UUID.
AccountSession create_local_session(const std::string& username,
                                    const std::string& skin_url = "",
                                    const std::string& cape_url = "");

// Returns the human-readable name for a login provider.
std::string auth_provider_name(AuthProvider provider);

// Returns the JVM -javaagent flag needed for Ely.by skins/capes/auth (or empty string).
std::string build_auth_jvm_flag(const AccountSession& session,
                                const std::string& injector_jar_path);

} // namespace mc
