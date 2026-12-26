#include "wifi_provision.h"

#include <WiFi.h>
#include <WiFiManager.h>

#include <cstring>

#include "config.h"

namespace {
void copyField(char* dst, size_t size, const char* src) {
    std::strncpy(dst, src, size - 1);
    dst[size - 1] = '\0';
}
}  // namespace

namespace wifi_provision {

void connect(Settings& settings) {
    WiFiManager wm;
    WiFiManagerParameter url("url", "Server URL (https://...)", settings.baseUrl, sizeof settings.baseUrl - 1);
    WiFiManagerParameter id("id", "Device ID", settings.deviceId, sizeof settings.deviceId - 1);
    WiFiManagerParameter token("token", "Device token", settings.token, sizeof settings.token - 1);
    wm.addParameter(&url);
    wm.addParameter(&id);
    wm.addParameter(&token);
    wm.setConfigPortalTimeout(cfg::kPortalTimeoutSec);

    bool saved = false;
    wm.setSaveParamsCallback([&saved] { saved = true; });

    const bool ok = settings.valid() ? wm.autoConnect(cfg::kPortalSsid)
                                     : wm.startConfigPortal(cfg::kPortalSsid);
    if (!ok) ESP.restart();

    if (saved) {
        copyField(settings.baseUrl, sizeof settings.baseUrl, url.getValue());
        copyField(settings.deviceId, sizeof settings.deviceId, id.getValue());
        copyField(settings.token, sizeof settings.token, token.getValue());
        settings_store::save(settings);
    }
}

void factoryReset() {
    WiFiManager wm;
    wm.resetSettings();
    settings_store::clear();
}

}  // namespace wifi_provision
