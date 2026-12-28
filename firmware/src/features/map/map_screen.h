#pragma once
#include "app/screen.h"
#include "backoff.h"
#include "net/map_client.h"

/** Full-screen map. Polls the server, redraws only when the picture changed. */
class MapScreen : public Screen {
public:
    explicit MapScreen(MapClient& client);

    void onEnter() override;
    void onTick(uint32_t nowMs) override;

private:
    void refresh(uint32_t nowMs);
    void showImage(size_t length);

    MapClient& client_;
    core::Backoff backoff_;
    uint32_t nextFetchAtMs_ = 0;
    bool hasImage_ = false;
};
