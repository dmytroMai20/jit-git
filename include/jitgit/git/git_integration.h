#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace jitgit::git {

/// Represents a Git object identifier.
struct ObjectId {
    std::string hash;  // SHA-1 or SHA-256 hex string
};

/// Interface for Git repository operations.
class GitIntegration {
public:
    GitIntegration() = default;
    ~GitIntegration() = default;

    // TODO: Initialize with a repository path
    bool init(const std::filesystem::path& repo_path);

    // TODO: Check if the repository is a partial clone
    bool is_partial_clone() const;

    // TODO: Fetch a single blob from the promisor remote
    bool fetch_blob(const std::string& hash);

    // TODO: Fetch multiple blobs in a single request
    bool fetch_blobs(const std::vector<std::string>& hashes);

    // TODO: Check if an object exists locally
    bool object_exists_locally(const std::string& hash) const;

    // TODO: Read a tree object and return its entries
    struct RawTreeEntry {
        std::string name;
        std::string hash;
        uint32_t mode;
    };
    std::vector<RawTreeEntry> read_tree(const std::string& tree_hash) const;

    // TODO: Resolve HEAD to a commit hash
    std::optional<std::string> resolve_head() const;

    // TODO: Get the tree hash from a commit
    std::optional<std::string> commit_tree(const std::string& commit_hash) const;

private:
    std::filesystem::path repo_path_;
    // TODO: libgit2 handle or subprocess wrapper
};

} // namespace jitgit::git
