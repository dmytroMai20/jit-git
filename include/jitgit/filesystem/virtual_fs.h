#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

namespace jitgit::filesystem {

/// Configuration for the virtual filesystem mount.
struct MountOptions {
    std::filesystem::path mount_point;
    bool foreground = false;
    bool debug = false;
    int num_threads = 4;
};

/// FUSE-based virtual filesystem that serves the repository working tree.
class VirtualFs {
public:
    VirtualFs() = default;
    ~VirtualFs() = default;

    // TODO: Initialize with repository and cache references
    bool init(const MountOptions& options);

    // TODO: Mount the filesystem (blocking until unmount)
    int mount();

    // TODO: Request unmount
    void unmount();

    // TODO: Check if currently mounted
    bool is_mounted() const;

private:
    MountOptions options_;
    bool mounted_ = false;

    // TODO: FUSE session handle
    // TODO: Reference to Repository for metadata
    // TODO: Reference to BlobCache for content
    // TODO: Reference to FetchScheduler for missing blobs
};

} // namespace jitgit::filesystem
