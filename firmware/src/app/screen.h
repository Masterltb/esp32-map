#pragma once
#include <cstdint>

/** Every full-screen feature implements this; main only talks to the current Screen. */
class Screen {
public:
    virtual ~Screen() = default;
    virtual void onEnter() = 0;
    virtual void onTick(uint32_t nowMs) = 0;
};
