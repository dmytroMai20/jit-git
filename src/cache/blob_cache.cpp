#include "jitgit/cache/blob_cache.h"

namespace jitgit::cache {

bool BlobCache::init([[maybe_unused]] const std::filesystem::path& cache_dir) {
    // TODO: Create cache directory if needed, load index from disk
    cache_dir_ = cache_dir;
    return false;
}

std::optional<std::vector<uint8_t>> BlobCache::lookup(
    [[maybe_unused]] const std::string& hash) const {
    // TODO: Check in-memory index, read from disk if present
    return std::nullopt;
}

bool BlobCache::store([[maybe_unused]] const std::string& hash,
                      [[maybe_unused]] const std::vector<uint8_t>& data) {
    // TODO: Write blob to disk, update in-memory index
    return false;
}

bool BlobCache::contains([[maybe_unused]] const std::string& hash) const {
    // TODO: Check if hash exists in index without loading content
    return false;
}

void BlobCache::evict_to_size([[maybe_unused]] uint64_t max_bytes) {
    // TODO: Implement LRU or size-based eviction
}

CacheStats BlobCache::stats() const {
    // TODO: Return current statistics
    return {};
}

} // namespace jitgit::cache
