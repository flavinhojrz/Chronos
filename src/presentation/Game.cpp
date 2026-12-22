#include "presentation/Game.hpp"

#include "presentation/Input.hpp"
#include "presentation/Renderer.hpp"

#include "raylib.h"

namespace chronos {

void Game::run() {
    InitWindow(UiLayout::kWindowWidth, UiLayout::kWindowHeight, "Chronos — Ecos do Tempo");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        TileCoord hoveredTile{};
        bool hasHoverTile = false;

        Input::process(session_, hoveredTile, hasHoverTile);
        session_.updateFrame(static_cast<double>(GetFrameTime()));
        Renderer::draw(session_, hoveredTile, hasHoverTile);
    }

    CloseWindow();
}

} // namespace chronos
