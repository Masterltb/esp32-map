#include "settings_store.h"

#include <Preferences.h>

namespace {
constexpr const char* kNamespace = "mapcfg";

void readInto(Preferences& p, const char* key, char* out, size_t size) {
    p.getString(key, out, size);
}
}  // namespace

namespace settings_store {

Settings load() {
    Settings s;
    Preferences p;
    p.begin(kNamespace, true);
    readInto(p, "url", s.baseUrl, sizeof s.baseUrl);
    readInto(p, "id", s.deviceId, sizeof s.deviceId);
    readInto(p, "token", s.token, sizeof s.token);
    p.end();
    return s;
}

void save(const Settings& s) {
    Preferences p;
    p.begin(kNamespace, false);
    p.putString("url", s.baseUrl);
    p.putString("id", s.deviceId);
    p.putString("token", s.token);
    p.end();
}

void clear() {
    Preferences p;
    p.begin(kNamespace, false);
    p.clear();
    p.end();
}

}  // namespace settings_store
