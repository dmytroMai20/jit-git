#include <cstdlib>
#include <iostream>

// Minimal test runner placeholder.
// Replace with GoogleTest or Catch2 when dependencies are introduced.

namespace {

int tests_run = 0;
int tests_passed = 0;

} // namespace

#define ASSERT_TRUE(expr)                                                       \
    do {                                                                        \
        ++tests_run;                                                            \
        if (!(expr)) {                                                          \
            std::cerr << "FAIL: " #expr " (" << __FILE__ << ":" << __LINE__    \
                      << ")\n";                                                 \
        } else {                                                                \
            ++tests_passed;                                                     \
        }                                                                       \
    } while (false)

// Declare test functions from other translation units
void test_repository();
void test_blob_cache();
void test_fetch_scheduler();
void test_virtual_fs();

int main() {
    std::cout << "jit-git test suite\n";
    std::cout << "==================\n\n";

    test_repository();
    test_blob_cache();
    test_fetch_scheduler();
    test_virtual_fs();

    std::cout << "\n" << tests_passed << "/" << tests_run << " tests passed.\n";
    return (tests_passed == tests_run) ? EXIT_SUCCESS : EXIT_FAILURE;
}
