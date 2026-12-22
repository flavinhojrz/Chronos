#pragma once

#include "core/Session.hpp"
#include "entities/Types.hpp"

namespace chronos {

struct UiLayout {
    static constexpr int kTileSize = 32;
    static constexpr int kMapOffsetX = 0;
    static constexpr int kMapOffsetY = 0;
    static constexpr int kMapWidthPx = Config::kMapWidth * kTileSize;   // 1024
    static constexpr int kMapHeightPx = Config::kMapHeight * kTileSize; // 640
    static constexpr int kHudX = kMapWidthPx;                           // 1024
    static constexpr int kHudWidth = 296;
    static constexpr int kWindowWidth = kMapWidthPx + kHudWidth;        // 1320
    static constexpr int kWindowHeight = kMapHeightPx;                  // 640

    // Botões do HUD
    static constexpr float kBtnX = static_cast<float>(kHudX + 16);
    static constexpr float kBtnW = static_cast<float>(kHudWidth - 32);
    static constexpr float kBtnH = 34.0f;
    static constexpr float kBtnPauseY = 346.0f;
    static constexpr float kBtnFastY = 388.0f;
    static constexpr float kBtnRewindY = 430.0f;
    static constexpr float kBtnActionY = 472.0f;
};

class Input {
public:
    static void process(Session& session, TileCoord& outHoveredTile, bool& outHasHoverTile);
};

} // namespace chronos
