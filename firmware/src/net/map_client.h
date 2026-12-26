#pragma once
#include <cstddef>
#include <cstdint>

#include "app/settings_store.h"

class MapClient {
public:
    enum class Status : uint8_t { Updated, NotModified, Error };

    struct Result {
        Status status = Status::Error;
        size_t length = 0;   // bytes written to the buffer when Updated
        int httpCode = 0;    // 0 when the request never completed
    };

    MapClient(const Settings& settings, uint8_t* buffer, size_t capacity);

    /** Conditional GET of map.jpg; remembers the ETag so unchanged maps cost no bandwidth. */
    Result fetch();

    /** Drop the remembered ETag so the next fetch downloads the picture again. */
    void forgetEtag() { etag_[0] = '\0'; }

private:
    const Settings& settings_;
    uint8_t* buffer_;
    size_t capacity_;
    char etag_[48] = "";
};
