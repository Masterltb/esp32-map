#pragma once
#include <cstdint>

namespace cfg {
constexpr uint32_t kRefreshMs = 60000;       // until GET /config exists (M4)
constexpr uint32_t kBackoffBaseMs = 5000;
constexpr uint32_t kBackoffMaxMs = 300000;
constexpr uint32_t kHttpTimeoutMs = 10000;
constexpr uint32_t kMaxJpegBytes = 64 * 1024;
constexpr const char* kPortalSsid = "ESP32-Map-Setup";
constexpr uint32_t kPortalTimeoutSec = 300;
constexpr uint8_t kResetPin = 0;             // BOOT button
constexpr uint32_t kResetHoldMs = 3000;
constexpr uint32_t kResetMaxSampleGapMs = 200;
constexpr uint8_t kBacklightPin = 21;
constexpr uint8_t kBacklightPercent = 80;
constexpr const char* kNtpServer = "pool.ntp.org";
}  // namespace cfg
