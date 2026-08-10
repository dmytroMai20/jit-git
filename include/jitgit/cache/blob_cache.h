#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace jitgit::cache {

/// Statistics for the blob cache.
struct CacheStats {
    uint64_t hits = 0;
    uint64_t misses = 0;
    uint64_t total_bytes = 0;
    uint64_t entry_count = 0;
};

/// Content-addressed blob cache keyed by Git object hash.
class BlobCache {
public:
    BlobCache() = default;
    ~BlobCache() = default;

    // TODO: Initialize cache with storage directory
    bool init(const std::filesystem::path& cache_dir);

    // TODO: Look up a blob by hash; returns content if cached
    std::optional<std::vector<uint8_t>> lookup(const std::string& hash) const;

    // TODO: Store a blob in the cache
    bool store(const std::string& hash, const std::vector<uint8_t>& data);

    // TODO: Check if a blob is cached without loading it
    bool contains(const std::string& hash) const;

    // TODO: Evict entries to bring cache under a size limit
    void evict_to_size(uint64_t max_bytes);

    // TODO: Get cache statistics
    CacheStats stats() const;

private:
    std::filesystem::path cache_dir_;
    // TODO: In-memory index, LRU tracking, mutex for thread safety
};

} // namespace jitgit::cache
