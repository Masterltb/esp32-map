#include "map_screen.h"

#include <Arduino.h>

#include "config.h"
#include "drivers/display.h"

extern uint8_t* gJpegBuffer;  // owned by main; sized cfg::kMaxJpegBytes

MapScreen::MapScreen(MapClient& client)
    : client_(client), backoff_(cfg::kBackoffBaseMs, cfg::kBackoffMaxMs) {}

void MapScreen::onEnter() {
    display::showMessage("Loading map...");
    nextFetchAtMs_ = millis();
}

void MapScreen::onTick(uint32_t nowMs) {
    if (static_cast<int32_t>(nowMs - nextFetchAtMs_) >= 0) refresh(nowMs);
}

void MapScreen::showImage(size_t length) {
    hasImage_ = display::drawJpeg(gJpegBuffer, length);
    display::drawStatusDot(hasImage_ ? display::Status::Ok : display::Status::Error);
    if (hasImage_) {
        backoff_.onSuccess();
        return;
    }
    client_.forgetEtag();  // otherwise the server answers 304 and the bad screen stays
    backoff_.onFailure();
    Serial.printf("map decode failed, retry in %u ms\n", static_cast<unsigned>(backoff_.nextDelayMs()));
}

void MapScreen::refresh(uint32_t nowMs) {
    const MapClient::Result r = client_.fetch();
    switch (r.status) {
        case MapClient::Status::Updated:
            showImage(r.length);
            break;
        case MapClient::Status::NotModified:
            display::drawStatusDot(display::Status::Ok);
            backoff_.onSuccess();
            break;
        case MapClient::Status::Error:
            backoff_.onFailure();
            if (hasImage_) {
                display::drawStatusDot(display::Status::Stale);  // keep the old picture visible
            } else {
                char code[24];
                std::snprintf(code, sizeof code, "HTTP %d", r.httpCode);
                display::showMessage("Map unavailable", code);
            }
            Serial.printf("map fetch failed (http %d), retry in %u ms\n", r.httpCode,
                          static_cast<unsigned>(backoff_.nextDelayMs()));
            break;
    }
    const uint32_t wait = backoff_.failures() ? backoff_.nextDelayMs() : cfg::kRefreshMs;
    nextFetchAtMs_ = nowMs + wait;
}
