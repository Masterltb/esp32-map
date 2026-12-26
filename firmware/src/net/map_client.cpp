#include "map_client.h"

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>

#include <cstring>

#include "config.h"
#include "jpeg_check.h"
#include "map_url.h"
#include "root_ca.h"

namespace {
bool readBody(Stream& stream, uint8_t* out, size_t expected) {
    size_t got = 0;
    const uint32_t deadline = millis() + cfg::kHttpTimeoutMs;
    while (got < expected && millis() < deadline) {
        const int avail = stream.available();
        if (avail <= 0) {
            delay(1);
            continue;
        }
        const size_t chunk = std::min(static_cast<size_t>(avail), expected - got);
        got += stream.readBytes(out + got, chunk);
    }
    return got == expected;
}
}  // namespace

MapClient::MapClient(const Settings& settings, uint8_t* buffer, size_t capacity)
    : settings_(settings), buffer_(buffer), capacity_(capacity) {}

MapClient::Result MapClient::fetch() {
    Result result;
    char url[160];
    if (!core::buildMapUrl(url, sizeof url, settings_.baseUrl, settings_.deviceId)) return result;

    WiFiClientSecure secure;
    WiFiClient plain;  // plain HTTP only for local development servers
    secure.setCACert(kRootCaPem);
    secure.setTimeout(cfg::kHttpTimeoutMs / 1000);
    WiFiClient& client = core::isHttps(url) ? static_cast<WiFiClient&>(secure) : plain;

    HTTPClient http;
    http.setTimeout(cfg::kHttpTimeoutMs);
    if (!http.begin(client, url)) return result;

    char auth[96];
    std::snprintf(auth, sizeof auth, "Bearer %s", settings_.token);
    http.addHeader("Authorization", auth);
    if (etag_[0]) http.addHeader("If-None-Match", etag_);
    const char* wanted[] = {"ETag"};
    http.collectHeaders(wanted, 1);

    result.httpCode = http.GET();
    if (result.httpCode == HTTP_CODE_NOT_MODIFIED) {
        result.status = Status::NotModified;
    } else if (result.httpCode == HTTP_CODE_OK) {
        const int len = http.getSize();
        if (len > 0 && static_cast<size_t>(len) <= capacity_ &&
            readBody(http.getStream(), buffer_, static_cast<size_t>(len)) &&
            core::looksLikeJpeg(buffer_, static_cast<size_t>(len))) {
            result.status = Status::Updated;
            result.length = static_cast<size_t>(len);
            std::strncpy(etag_, http.header("ETag").c_str(), sizeof etag_ - 1);
        }
    }
    http.end();
    return result;
}
