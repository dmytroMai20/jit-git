# Test configuration
# Using a minimal custom test framework until a dependency like GoogleTest is introduced.

add_executable(jitgit_tests
    main_test.cpp
    repository/repository_test.cpp
    cache/blob_cache_test.cpp
    scheduler/fetch_scheduler_test.cpp
    filesystem/virtual_fs_test.cpp
)

target_link_libraries(jitgit_tests PRIVATE jitgit_lib)

add_test(NAME jitgit_tests COMMAND jitgit_tests)
