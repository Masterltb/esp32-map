#pragma once
#include <cstddef>

struct Settings {
    char baseUrl[96] = "";
    char deviceId[40] = "";
    char token[72] = "";

    bool valid() const { return baseUrl[0] && deviceId[0] && token[0]; }
};

namespace settings_store {
Settings load();
void save(const Settings& s);
void clear();
}  // namespace settings_store
