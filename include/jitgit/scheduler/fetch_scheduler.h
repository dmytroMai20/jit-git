#pragma once

#include <chrono>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace jitgit::scheduler {

/// Configuration for the fetch scheduler.
struct SchedulerConfig {
    std::chrono::milliseconds initial_batch_window{2};
    std::chrono::milliseconds max_batch_window{64};
    uint32_t max_batch_size = 100;
    uint32_t max_concurrency = 4;
    double window_growth_factor = 2.0;
    double window_shrink_factor = 0.5;
};

/// Result of a blob fetch operation.
struct FetchResult {
    std::string hash;
    bool success = false;
    std::vector<uint8_t> data;
};

/// Callback type for fetch completion.
using FetchCallback = std::function<void(const FetchResult&)>;

/// Batching scheduler for blob fetch requests.
///
/// Deduplicates requests, batches temporally close requests,
/// and manages concurrency to balance latency and throughput.
class FetchScheduler {
public:
    FetchScheduler() = default;
    ~FetchScheduler() = default;

    // TODO: Initialize with configuration
    void init(const SchedulerConfig& config);

    // TODO: Submit a blob fetch request (async, calls callback on completion)
    void request_blob(const std::string& hash, FetchCallback callback);

    // TODO: Start the scheduler event loop
    void start();

    // TODO: Stop the scheduler and drain pending requests
    void stop();

    // TODO: Get current batch window (for diagnostics)
    std::chrono::milliseconds current_batch_window() const;

    // TODO: Get number of pending requests
    uint32_t pending_count() const;

private:
    SchedulerConfig config_;
    // TODO: Request queue, deduplication map, timer, thread pool
};

} // namespace jitgit::scheduler
