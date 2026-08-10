#include "jitgit/scheduler/fetch_scheduler.h"

namespace jitgit::scheduler {

void FetchScheduler::init([[maybe_unused]] const SchedulerConfig& config) {
    // TODO: Store config, initialize timer and thread pool
    config_ = config;
}

void FetchScheduler::request_blob([[maybe_unused]] const std::string& hash,
                                  [[maybe_unused]] FetchCallback callback) {
    // TODO: Enqueue request, deduplicate, start/extend batch window
}

void FetchScheduler::start() {
    // TODO: Start scheduler event loop thread
}

void FetchScheduler::stop() {
    // TODO: Signal stop, drain pending requests, join thread
}

std::chrono::milliseconds FetchScheduler::current_batch_window() const {
    // TODO: Return current adaptive batch window duration
    return config_.initial_batch_window;
}

uint32_t FetchScheduler::pending_count() const {
    // TODO: Return number of queued/in-flight requests
    return 0;
}

} // namespace jitgit::scheduler
