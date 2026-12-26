#pragma once
#include <cstddef>
#include <cstdint>

namespace core {

/** Cheap sanity check before handing bytes to the decoder: SOI at start, EOI at end. */
inline bool looksLikeJpeg(const uint8_t* data, size_t len) {
    return len >= 4 && data[0] == 0xFF && data[1] == 0xD8 && data[len - 2] == 0xFF &&
           data[len - 1] == 0xD9;
}

}  // namespace core
