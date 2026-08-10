#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace jitgit::network {

/// Result of a network fetch operation for a single blob.
struct BlobFetchResult {
    std::string hash;
    bool success = false;
    std::vector<uint8_t> data;
    std::string error_message;
};

/// Abstract network client for fetching Git blobs.
///
/// Initially wraps Git's promisor remote fetch mechanism.
/// The abstraction allows future replacement with a custom optimized transport.
class NetworkClient {
public:
    NetworkClient() = default;
    virtual ~NetworkClient() = default;

    // TODO: Initialize with remote configuration
    virtual bool init(const std::string& repo_path) = 0;

    // TODO: Fetch a single blob
    virtual BlobFetchResult fetch_blob(const std::string& hash) = 0;

    // TODO: Fetch multiple blobs in a batch
    virtual std::vector<BlobFetchResult> fetch_blobs(const std::vector<std::string>& hashes) = 0;

    // TODO: Check connectivity to remote
    virtual bool is_connected() const = 0;
};

/// Default implementation using Git subprocess/libgit2.
class GitNetworkClient : public NetworkClient {
public:
    GitNetworkClient() = default;
    ~GitNetworkClient() override = default;

    bool init(const std::string& repo_path) override;
    BlobFetchResult fetch_blob(const std::string& hash) override;
    std::vector<BlobFetchResult> fetch_blobs(const std::vector<std::string>& hashes) override;
    bool is_connected() const override;

private:
    std::string repo_path_;
    // TODO: Git subprocess or libgit2 state
};

} // namespace jitgit::network
