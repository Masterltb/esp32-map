#pragma once
#include <cstdint>

namespace core {

/**
 * Detects a button held down for holdMs. Feed it one sample per poll.
 * A gap longer than maxGapMs between samples restarts the count, because the button
 * may have been released while nobody was looking. No Arduino dependency.
 */
class LongPress {
public:
    constexpr LongPress(uint32_t holdMs, uint32_t maxGapMs) : holdMs_(holdMs), maxGapMs_(maxGapMs) {}

    /** Returns true once the button has been seen down continuously for holdMs. */
    bool update(bool pressed, uint32_t nowMs) {
        const bool continued = down_ && nowMs - lastMs_ <= maxGapMs_;
        down_ = pressed;
        lastMs_ = nowMs;
        if (!pressed) return false;
        if (!continued) startMs_ = nowMs;
        return nowMs - startMs_ >= holdMs_;
    }

private:
    uint32_t holdMs_;
    uint32_t maxGapMs_;
    uint32_t startMs_ = 0;
    uint32_t lastMs_ = 0;
    bool down_ = false;
};

}  // namespace core
