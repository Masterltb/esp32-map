#pragma once

namespace reset_button {

void begin();
/** Call every loop. True once BOOT has been held for cfg::kResetHoldMs. */
bool heldLongEnough();
/** Blocks until the button is let go. */
void waitForRelease();

}  // namespace reset_button
