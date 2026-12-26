#include "display.h"

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <TJpg_Decoder.h>

#include "config.h"

namespace {
constexpr uint8_t kBacklightChannel = 0;
TFT_eSPI tft;

bool blitBlock(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap) {
    if (y >= tft.height()) return false;  // stop decoding: off-screen
    tft.pushImage(x, y, w, h, bitmap);
    return true;
}

uint16_t colorFor(display::Status s) {
    switch (s) {
        case display::Status::Ok: return TFT_GREEN;
        case display::Status::Stale: return TFT_ORANGE;
        default: return TFT_RED;
    }
}
}  // namespace

namespace display {

void begin() {
    tft.init();
    tft.setRotation(1);  // landscape 320x240
    tft.fillScreen(TFT_BLACK);
    ledcSetup(kBacklightChannel, 5000, 8);
    ledcAttachPin(cfg::kBacklightPin, kBacklightChannel);
    setBrightness(cfg::kBacklightPercent);
    TJpgDec.setJpgScale(1);
    TJpgDec.setSwapBytes(true);
    TJpgDec.setCallback(blitBlock);
}

void setBrightness(uint8_t percent) {
    if (percent > 100) percent = 100;
    ledcWrite(kBacklightChannel, static_cast<uint32_t>(percent) * 255 / 100);
}

void showMessage(const char* line1, const char* line2) {
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextDatum(MC_DATUM);
    tft.drawString(line1, tft.width() / 2, tft.height() / 2 - 12, 4);
    if (line2) tft.drawString(line2, tft.width() / 2, tft.height() / 2 + 20, 2);
}

bool drawJpeg(const uint8_t* data, size_t len) {
    return TJpgDec.drawJpg(0, 0, data, static_cast<uint32_t>(len)) == JDR_OK;
}

void drawStatusDot(Status status) {
    tft.fillCircle(tft.width() - 8, 8, 4, colorFor(status));
}

}  // namespace display
