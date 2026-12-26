#pragma once
#include <cstdint>

namespace core {

/** Exponential backoff: base, 2*base, 4*base ... capped at max. No Arduino dependency. */
class Backoff {
public:
    constexpr Backoff(uint32_t baseMs, uint32_t maxMs) : baseMs_(baseMs), maxMs_(maxMs) {}

    void onSuccess() { failures_ = 0; }
    void onFailure() { if (failures_ < kMaxShift) ++failures_; }

    uint32_t failures() const { return failures_; }

    /** Delay to wait before the next attempt (0 after a success). */
    uint32_t nextDelayMs() const {
        if (failures_ == 0) return 0;
        const uint64_t delay = static_cast<uint64_t>(baseMs_) << (failures_ - 1);
        return delay > maxMs_ ? maxMs_ : static_cast<uint32_t>(delay);
    }

private:
    static constexpr uint8_t kMaxShift = 16;
    uint32_t baseMs_;
    uint32_t maxMs_;
    uint8_t failures_ = 0;
};

}  // namespace core
