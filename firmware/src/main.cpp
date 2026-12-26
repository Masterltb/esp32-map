// Wiring only: no feature logic lives here.
#include <Arduino.h>
#include <WiFi.h>
#include <time.h>

#include "app/settings_store.h"
#include "config.h"
#include "drivers/display.h"
#include "features/map/map_screen.h"
#include "net/map_client.h"
#include "net/wifi_provision.h"

uint8_t* gJpegBuffer = nullptr;

namespace {
Settings settings;
MapClient* client = nullptr;
MapScreen* screen = nullptr;

void haltWithMessage(const char* msg) {
    display::showMessage(msg);
    for (;;) delay(1000);
}

bool resetRequested() {
    pinMode(cfg::kResetPin, INPUT_PULLUP);
    const uint32_t start = millis();
    while (digitalRead(cfg::kResetPin) == LOW) {
        if (millis() - start >= cfg::kResetHoldMs) return true;
        delay(20);
    }
    return false;
}

void syncClock() {
    configTime(0, 0, cfg::kNtpServer);  // TLS certificate validation needs real time
    for (int i = 0; i < 40 && time(nullptr) < 1700000000; ++i) delay(250);
}
}  // namespace

void setup() {
    Serial.begin(115200);
    display::begin();

    if (resetRequested()) {
        display::showMessage("Resetting...");
        wifi_provision::factoryReset();
        ESP.restart();
    }

    gJpegBuffer = static_cast<uint8_t*>(malloc(cfg::kMaxJpegBytes));
    if (!gJpegBuffer) haltWithMessage("Out of memory");

    settings = settings_store::load();
    display::showMessage("Connecting Wi-Fi", settings.valid() ? nullptr : "Join: ESP32-Map-Setup");
    wifi_provision::connect(settings);
    syncClock();

    client = new MapClient(settings, gJpegBuffer, cfg::kMaxJpegBytes);
    screen = new MapScreen(*client);
    screen->onEnter();
}

void loop() {
    screen->onTick(millis());
    delay(50);
}
