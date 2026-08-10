#include "jitgit/repository/repository.h"

namespace jitgit::repository {

bool Repository::open([[maybe_unused]] const std::filesystem::path& repo_path) {
    // TODO: Open Git repository, load HEAD tree, build path index
    repo_path_ = repo_path;
    return false;
}

std::optional<std::string> Repository::resolve_blob_hash(
    [[maybe_unused]] const std::filesystem::path& path) const {
    // TODO: Traverse tree to find blob hash for the given path
    return std::nullopt;
}

std::vector<TreeEntry> Repository::list_entries(
    [[maybe_unused]] const std::filesystem::path& dir_path) const {
    // TODO: Return entries for the given directory from the tree
    return {};
}

bool Repository::is_blob_available([[maybe_unused]] const std::string& hash) const {
    // TODO: Check if blob exists in local object database or cache
    return false;
}

std::optional<std::string> Repository::head_tree_hash() const {
    // TODO: Resolve HEAD → commit → tree hash
    return std::nullopt;
}

} // namespace jitgit::repository
