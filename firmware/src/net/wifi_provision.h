#pragma once
#include "app/settings_store.h"

namespace wifi_provision {
/**
 * Connects with saved Wi-Fi credentials, or opens a captive portal ("ESP32-Map-Setup")
 * where the user enters Wi-Fi + server URL + device id + device token.
 * Updates `settings` (and persists them) when the portal saved new values.
 * Restarts the chip if the portal times out.
 */
void connect(Settings& settings);
/** Forget Wi-Fi and app settings. */
void factoryReset();
}  // namespace wifi_provision
