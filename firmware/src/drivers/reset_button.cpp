#include "reset_button.h"

#include <Arduino.h>

#include "config.h"
#include "long_press.h"

namespace {
core::LongPress press(cfg::kResetHoldMs, cfg::kResetMaxSampleGapMs);

bool isDown() { return digitalRead(cfg::kResetPin) == LOW; }
}  // namespace

namespace reset_button {

void begin() { pinMode(cfg::kResetPin, INPUT_PULLUP); }

bool heldLongEnough() { return press.update(isDown(), millis()); }

void waitForRelease() {
    while (isDown()) delay(20);
}

}  // namespace reset_button
