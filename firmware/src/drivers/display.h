#pragma once

#include <cstddef>
#include <cstdint>

namespace display {

enum class Status : uint8_t { Ok, Stale, Error };

void begin();
void setBrightness(uint8_t percent);
void showMessage(const char* line1, const char* line2 = nullptr);
/** Decodes a JPEG and draws it full-screen. Returns false if decoding failed. */
bool drawJpeg(const uint8_t* data, size_t len);
/** Small coloured dot in the corner: green fresh, amber stale, red error. */
void drawStatusDot(Status status);

}  // namespace display
