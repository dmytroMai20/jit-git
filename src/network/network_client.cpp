#include "jitgit/network/network_client.h"

namespace jitgit::network {

bool GitNetworkClient::init([[maybe_unused]] const std::string& repo_path) {
    // TODO: Validate repository, check remote connectivity
    repo_path_ = repo_path;
    return false;
}

BlobFetchResult GitNetworkClient::fetch_blob([[maybe_unused]] const std::string& hash) {
    // TODO: Invoke git fetch or libgit2 to retrieve a single blob
    return {hash, false, {}, "Not implemented"};
}

std::vector<BlobFetchResult> GitNetworkClient::fetch_blobs(
    [[maybe_unused]] const std::vector<std::string>& hashes) {
    // TODO: Batch-fetch blobs via Git's pack protocol
    std::vector<BlobFetchResult> results;
    results.reserve(hashes.size());
    for (const auto& h : hashes) {
        results.push_back({h, false, {}, "Not implemented"});
    }
    return results;
}

bool GitNetworkClient::is_connected() const {
    // TODO: Check if remote is reachable
    return false;
}

} // namespace jitgit::network
