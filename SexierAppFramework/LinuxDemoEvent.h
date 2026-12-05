#pragma once
#ifndef _WIN32
#include <condition_variable>
#include <mutex>

namespace Sexier {
class LinuxDemoEvent {
    std::mutex mutex_;
    std::condition_variable cv_;
    bool signaled_;
    const bool manualReset_;
public:
    explicit LinuxDemoEvent(bool manualReset = true, bool initiallySignaled = false)
        : signaled_(initiallySignaled), manualReset_(manualReset) {}
    void Signal() {
        std::lock_guard<std::mutex> lock(mutex_);
        signaled_ = true;
        if (manualReset_) cv_.notify_all(); else cv_.notify_one();
    }
    void Reset() {
        std::lock_guard<std::mutex> lock(mutex_);
        signaled_ = false;
    }
    void Wait() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return signaled_; });
        if (!manualReset_) signaled_ = false;
    }
    bool TryWait() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!signaled_) return false;
        if (!manualReset_) signaled_ = false;
        return true;
    }
};
}
#endif
