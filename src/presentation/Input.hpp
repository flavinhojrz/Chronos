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

    // Botões principais do HUD
    static constexpr float kBtnX = static_cast<float>(kHudX + 16);
    static constexpr float kBtnW = static_cast<float>(kHudWidth - 32);
    static constexpr float kBtnH = 32.0f;
    static constexpr float kBtnPauseY = 338.0f;
    static constexpr float kBtnFastY = 376.0f;
    static constexpr float kBtnRewindY = 414.0f;
    static constexpr float kBtnActionY = 452.0f;

    // Barra de opções V0.2 ([M] Som, [C] Contraste, [I] Info)
    static constexpr float kOptY = 492.0f;
    static constexpr float kOptH = 26.0f;
    static constexpr float kOptW = 84.0f;
};

struct PresentationSettings {
    int volumeLevel = 2;      // 0=Mudo, 1=50%, 2=100%
    bool highContrast = false;
    bool showMetrics = false;
    bool showHelp = false;
    float rewindFlashTimer = 0.0f;
    ItemType selectedTool = ItemType::Potion;
};

struct InputEvents {
    bool volumeChanged = false;
    bool rewindTriggered = false;
    bool pauseToggled = false;
};

class Input {
public:
    static InputEvents process(Session& session,
                               PresentationSettings& settings,
                               TileCoord& outHoveredTile,
                               bool& outHasHoverTile);
};

} // namespace chronos
