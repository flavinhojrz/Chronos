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
    static constexpr int kHudWidth = 276;
    static constexpr int kWindowWidth = kMapWidthPx + kHudWidth;        // 1300
    static constexpr int kWindowHeight = kMapHeightPx;                  // 640
};

class Input {
public:
    static void process(Session& session, TileCoord& outHoveredTile, bool& outHasHoverTile);
};

} // namespace chronos
