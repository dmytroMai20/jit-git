#include <iostream>
#include <string>
#include <vector>

namespace {

void print_usage() {
    std::cout << "jit-git — Git-aware JIT materialized working tree\n"
              << "\n"
              << "Usage:\n"
              << "  jit-git clone <repository>    Clone repository metadata\n"
              << "  jit-git mount <repo> <mount>  Mount virtual working tree\n"
              << "  jit-git unmount <mount>       Unmount working tree\n"
              << "  jit-git status                Show cache/mount statistics\n"
              << "  jit-git --help                Show this help\n"
              << "  jit-git --version             Show version\n"
              << "\n"
              << "Note: This is an early prototype. No commands are implemented yet.\n";
}

void print_version() {
    std::cout << "jit-git 0.1.0 (skeleton — not yet functional)\n";
}

} // namespace

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc);

    if (args.empty() || args[0] == "--help" || args[0] == "-h") {
        print_usage();
        return 0;
    }

    if (args[0] == "--version" || args[0] == "-v") {
        print_version();
        return 0;
    }

    // TODO: Implement command dispatch
    // Commands: clone, mount, unmount, status
    std::cerr << "jit-git: command '" << args[0] << "' is not yet implemented.\n";
    return 1;
}
