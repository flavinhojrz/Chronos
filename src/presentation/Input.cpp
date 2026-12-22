#include "presentation/Input.hpp"

#include "raylib.h"

namespace chronos {

namespace {

bool isPointInRect(Vector2 p, float x, float y, float w, float h) {
    return p.x >= x && p.x <= x + w && p.y >= y && p.y <= y + h;
}

} // namespace

InputEvents Input::process(Session& session,
                           PresentationSettings& settings,
                           TileCoord& outHoveredTile,
                           bool& outHasHoverTile) {
    InputEvents events;
    const Vector2 mouse = GetMousePosition();
    outHasHoverTile = false;

    if (mouse.x >= UiLayout::kMapOffsetX &&
        mouse.x < UiLayout::kMapOffsetX + UiLayout::kMapWidthPx &&
        mouse.y >= UiLayout::kMapOffsetY &&
        mouse.y < UiLayout::kMapOffsetY + UiLayout::kMapHeightPx) {
        const int tx = static_cast<int>((mouse.x - UiLayout::kMapOffsetX) / UiLayout::kTileSize);
        const int ty = static_cast<int>((mouse.y - UiLayout::kMapOffsetY) / UiLayout::kTileSize);
        outHoveredTile = TileCoord{tx, ty};
        outHasHoverTile = true;
    }

    // Teclado por borda (pressionamento único)
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
        if (session.screen() == ScreenState::Title) {
            session.startExpedition();
        } else if (session.screen() == ScreenState::DeathDecision) {
            session.acceptDeath();
        } else if (session.screen() == ScreenState::Victory || session.screen() == ScreenState::Defeat) {
            session.startNewRun();
        }
    }

    if (IsKeyPressed(KEY_SPACE)) {
        if (session.togglePause().success) {
            events.pauseToggled = true;
        }
    }

    if (IsKeyPressed(KEY_F)) {
        session.toggleFastForward();
    }

    if (IsKeyPressed(KEY_R)) {
        if (session.rewind().success) {
            events.rewindTriggered = true;
        }
    }

    if (IsKeyPressed(KEY_N)) {
        if (session.screen() != ScreenState::Title) {
            session.startNewRun();
        }
    }

    if (IsKeyPressed(KEY_M)) {
        settings.volumeLevel = (settings.volumeLevel + 1) % 3;
        events.volumeChanged = true;
    }

    if (IsKeyPressed(KEY_C)) {
        settings.highContrast = !settings.highContrast;
    }

    if (IsKeyPressed(KEY_I)) {
        settings.showMetrics = !settings.showMetrics;
    }

    if (IsKeyPressed(KEY_H)) {
        settings.showHelp = !settings.showHelp;
    }

    if (IsKeyPressed(KEY_TAB)) {
        settings.selectedTool = (settings.selectedTool == ItemType::Potion)
                                    ? ItemType::StasisSeal
                                    : ItemType::Potion;
    }

    if (session.screen() == ScreenState::Title) {
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
            session.selectLayout(session.selectedLayout() + 1);
        } else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
            session.selectLayout(session.selectedLayout() - 1);
        } else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            const int nextP = (static_cast<int>(session.selectedPersonality()) + 1) % 4;
            session.selectPersonality(static_cast<HeroPersonality>(nextP));
        } else if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            const int prevP = (static_cast<int>(session.selectedPersonality()) + 3) % 4;
            session.selectPersonality(static_cast<HeroPersonality>(prevP));
        } else if (IsKeyPressed(KEY_G)) {
            session.setCampaignMode(!session.isCampaignMode());
        }
    }

    // Mouse esquerdo: colocar objeto temporal no mapa ou clicar nos botões do HUD
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (outHasHoverTile && session.screen() == ScreenState::Playing) {
            session.placeItem(outHoveredTile, settings.selectedTool);
            return events;
        }

        const float bx = UiLayout::kBtnX;
        const float bw = UiLayout::kBtnW;
        const float bh = UiLayout::kBtnH;

        if (isPointInRect(mouse, bx, UiLayout::kBtnPauseY, bw, bh)) {
            if (session.togglePause().success) events.pauseToggled = true;
        } else if (isPointInRect(mouse, bx, UiLayout::kBtnFastY, bw, bh)) {
            session.toggleFastForward();
        } else if (isPointInRect(mouse, bx, UiLayout::kBtnRewindY, bw, bh)) {
            if (session.rewind().success) events.rewindTriggered = true;
        } else if (isPointInRect(mouse, bx, UiLayout::kBtnActionY, bw, bh)) {
            if (session.screen() == ScreenState::Title) {
                session.startExpedition();
            } else if (session.screen() == ScreenState::DeathDecision) {
                session.acceptDeath();
            } else {
                session.startNewRun();
            }
        } else if (isPointInRect(mouse, bx, UiLayout::kOptY, UiLayout::kOptW, UiLayout::kOptH)) {
            settings.volumeLevel = (settings.volumeLevel + 1) % 3;
            events.volumeChanged = true;
        } else if (isPointInRect(mouse, bx + UiLayout::kOptW + 6.0f, UiLayout::kOptY, UiLayout::kOptW, UiLayout::kOptH)) {
            settings.highContrast = !settings.highContrast;
        } else if (isPointInRect(mouse, bx + (UiLayout::kOptW + 6.0f) * 2.0f, UiLayout::kOptY, UiLayout::kOptW, UiLayout::kOptH)) {
            settings.showMetrics = !settings.showMetrics;
        }
    }

    return events;
}

} // namespace chronos
