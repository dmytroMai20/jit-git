cmake_minimum_required(VERSION 3.20)

project(jit-git
    VERSION 0.1.0
    DESCRIPTION "Experimental Git-aware JIT materialized working tree for large monorepos"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(JITGIT_BUILD_TESTS "Build unit tests" ON)
option(JITGIT_BUILD_BENCHMARKS "Build benchmarks" OFF)

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Library sources (placeholder stubs)
add_library(jitgit_lib STATIC
    src/repository/repository.cpp
    src/git/git_integration.cpp
    src/filesystem/virtual_fs.cpp
    src/cache/blob_cache.cpp
    src/scheduler/fetch_scheduler.cpp
    src/network/network_client.cpp
)

target_include_directories(jitgit_lib PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

# Main executable
add_executable(jit-git src/cli/main.cpp)
target_link_libraries(jit-git PRIVATE jitgit_lib)

# Tests
if(JITGIT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Benchmarks
if(JITGIT_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
