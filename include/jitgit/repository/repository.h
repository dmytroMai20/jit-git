#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace jitgit::repository {

/// Represents a file entry in the repository tree.
struct TreeEntry {
    std::string name;
    std::string blob_hash;
    uint32_t mode;
    uint64_t size;
    bool is_directory;
};

/// Manages repository metadata: trees, paths, blob hashes, materialization state.
class Repository {
public:
    Repository() = default;
    ~Repository() = default;

    // TODO: Open a Git repository at the given path
    bool open(const std::filesystem::path& repo_path);

    // TODO: Resolve a path to its blob hash
    std::optional<std::string> resolve_blob_hash(const std::filesystem::path& path) const;

    // TODO: List entries in a directory
    std::vector<TreeEntry> list_entries(const std::filesystem::path& dir_path) const;

    // TODO: Check if a blob is locally available
    bool is_blob_available(const std::string& hash) const;

    // TODO: Get the root tree hash for HEAD
    std::optional<std::string> head_tree_hash() const;

private:
    std::filesystem::path repo_path_;
    // TODO: Internal state (tree cache, object database reference, etc.)
};

} // namespace jitgit::repository
