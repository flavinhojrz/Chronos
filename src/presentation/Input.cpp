#include "presentation/Input.hpp"

#include "raylib.h"

namespace chronos {

namespace {

bool isPointInRect(Vector2 p, float x, float y, float w, float h) {
    return p.x >= x && p.x <= x + w && p.y >= y && p.y <= y + h;
}

} // namespace

void Input::process(Session& session, TileCoord& outHoveredTile, bool& outHasHoverTile) {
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
        session.togglePause();
    }

    if (IsKeyPressed(KEY_F)) {
        session.toggleFastForward();
    }

    if (IsKeyPressed(KEY_R)) {
        session.rewind();
    }

    if (IsKeyPressed(KEY_N)) {
        if (session.screen() != ScreenState::Title) {
            session.startNewRun();
        }
    }

    // Mouse esquerdo: colocar poção no mapa ou clicar nos botões do HUD
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (outHasHoverTile && session.screen() == ScreenState::Playing) {
            session.placePotion(outHoveredTile);
            return;
        }

        const float bx = UiLayout::kBtnX;
        const float bw = UiLayout::kBtnW;
        const float bh = UiLayout::kBtnH;

        if (isPointInRect(mouse, bx, UiLayout::kBtnPauseY, bw, bh)) {
            session.togglePause();
        } else if (isPointInRect(mouse, bx, UiLayout::kBtnFastY, bw, bh)) {
            session.toggleFastForward();
        } else if (isPointInRect(mouse, bx, UiLayout::kBtnRewindY, bw, bh)) {
            session.rewind();
        } else if (isPointInRect(mouse, bx, UiLayout::kBtnActionY, bw, bh)) {
            if (session.screen() == ScreenState::Title) {
                session.startExpedition();
            } else if (session.screen() == ScreenState::DeathDecision) {
                session.acceptDeath();
            } else {
                session.startNewRun();
            }
        }
    }
}

} // namespace chronos
