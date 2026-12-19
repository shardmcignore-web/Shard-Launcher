cmake_minimum_required(VERSION 3.20)
project(ShardLauncher LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(nlohmann_json)

find_package(CURL REQUIRED)

add_library(launcher_core STATIC
    src/version_manifest.cpp
    src/launch_config.cpp
    src/auth.cpp
    src/mod_manager.cpp
)
target_include_directories(launcher_core PUBLIC core/include)
target_link_libraries(launcher_core PUBLIC
    nlohmann_json::nlohmann_json
    CURL::libcurl
)

add_executable(launcher_cli
    src/main.cpp
)
target_link_libraries(launcher_cli PRIVATE launcher_core)
