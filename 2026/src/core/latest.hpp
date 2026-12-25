#pragma once
#include <array>
#include <atomic>
#include <cstdint>

namespace fpn {

// Holds the most recent value written by one thread for another one to read.
//
// Three slots: the writer owns one, the reader owns another, and the third is
// exchanged between them with a single atomic operation. The writer never waits
// and the reader never sees a half-written value. Values that nobody read in
// time are overwritten, which is the point.
//
// Exactly one writer thread and one reader thread.
template <class T>
class Latest {
public:
    // --- Writer ---
    T& back() { return slots_[back_]; }

    void publish() {
        back_ = middle_.exchange(back_ | kFresh, std::memory_order_acq_rel) & kIndex;
        middle_.notify_one();
    }

    // Wakes the reader for good. Call it after the last publish().
    void close() {
        middle_.fetch_or(kClosed, std::memory_order_release);
        middle_.notify_one();
    }

    // --- Reader ---
    // Takes the newest value, if there is one that has not been seen yet.
    bool refresh() {
        if (!(middle_.load(std::memory_order_relaxed) & kFresh)) return false;
        const auto taken = middle_.exchange(front_, std::memory_order_acq_rel);
        front_ = taken & kIndex;
        closed_ |= (taken & kClosed) != 0;
        return true;
    }

    // Whether there is a newer value than front(). It does not take it.
    bool hasNew() const { return (middle_.load(std::memory_order_relaxed) & kFresh) != 0; }

    // Sleeps until there is a new value. Returns false once closed and drained.
    bool wait() {
        for (;;) {
            if (refresh()) return true;
            const auto seen = middle_.load(std::memory_order_acquire);
            if (seen & kFresh) continue;
            if (closed_ || (seen & kClosed)) return false;
            middle_.wait(seen, std::memory_order_acquire);
        }
    }

    const T& front() const { return slots_[front_]; }

private:
    static constexpr std::uint8_t kIndex = 3, kFresh = 4, kClosed = 8;

    std::array<T, 3> slots_{};
    std::uint8_t back_ = 0;                // writer only
    std::atomic<std::uint8_t> middle_{1};
    std::uint8_t front_ = 2;               // reader only
    bool closed_ = false;                  // reader only
};

}  // namespace fpn
