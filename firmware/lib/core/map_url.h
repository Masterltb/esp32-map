#pragma once
#include <cstddef>
#include <cstdio>
#include <cstring>

namespace core {

inline bool isHttps(const char* url) { return std::strncmp(url, "https://", 8) == 0; }

inline bool hasHttpScheme(const char* url) { return isHttps(url) || std::strncmp(url, "http://", 7) == 0; }

/**
 * Writes "<baseUrl>/api/device/<deviceId>/map.jpg" into out.
 * Returns false (and leaves out empty) on a bad scheme, empty id, or truncation.
 */
inline bool buildMapUrl(char* out, size_t outSize, const char* baseUrl, const char* deviceId) {
    if (outSize == 0) return false;
    out[0] = '\0';
    if (!baseUrl || !deviceId || deviceId[0] == '\0' || !hasHttpScheme(baseUrl)) return false;

    size_t baseLen = std::strlen(baseUrl);
    while (baseLen > 0 && baseUrl[baseLen - 1] == '/') --baseLen;

    const int written = std::snprintf(out, outSize, "%.*s/api/device/%s/map.jpg",
                                      static_cast<int>(baseLen), baseUrl, deviceId);
    if (written < 0 || static_cast<size_t>(written) >= outSize) {
        out[0] = '\0';
        return false;
    }
    return true;
}

}  // namespace core
