#include "presentation/Renderer.hpp"

#include "core/Config.hpp"
#include "presentation/Input.hpp"

#include "raylib.h"

#include <cstdio>

namespace chronos {

namespace {

void drawHealthBar(int x, int y, int w, int h, int hp, int maxHp, Color fill) {
    DrawRectangle(x, y, w, h, Color{30, 30, 35, 220});
    const float ratio = maxHp > 0 ? static_cast<float>(hp) / static_cast<float>(maxHp) : 0.0f;
    const int fillW = static_cast<int>(static_cast<float>(w) * ratio);
    if (fillW > 0) {
        DrawRectangle(x, y, fillW, h, fill);
    }
    DrawRectangleLines(x, y, w, h, Color{180, 180, 190, 200});
}

void drawMap(const Session& session) {
    const TileMap& map = session.map();
    const int ts = UiLayout::kTileSize;

    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            const int px = UiLayout::kMapOffsetX + x * ts;
            const int py = UiLayout::kMapOffsetY + y * ts;
            const TileType tt = map.at(x, y);

            Color base = Color{36, 40, 50, 255};
            if (tt == TileType::Wall) {
                base = Color{20, 22, 28, 255};
            } else if (tt == TileType::Sanctuary || tt == TileType::Spawn) {
                base = Color{28, 72, 82, 255};
            } else if (tt == TileType::BossGoal) {
                base = Color{68, 28, 38, 255};
            } else if (tt == TileType::TrapFloor) {
                base = Color{48, 38, 44, 255};
            }

            DrawRectangle(px, py, ts, ts, base);
            DrawRectangleLines(px, py, ts, ts, Color{28, 30, 38, 120});

            if (tt == TileType::Wall) {
                DrawRectangle(px + 3, py + 3, ts - 6, ts - 6, Color{42, 46, 56, 255});
            } else if (tt == TileType::Spawn) {
                DrawCircleLines(px + ts / 2, py + ts / 2, 10.0f, Color{110, 230, 240, 200});
            } else if (tt == TileType::BossGoal) {
                DrawRectangleLines(px + 5, py + 5, ts - 10, ts - 10, Color{230, 180, 80, 200});
            }
        }
    }
}

void drawEntities(const Session& session) {
    const WorldState& ws = session.world();
    const int ts = UiLayout::kTileSize;

    // Armadilhas
    for (const Trap& trap : ws.traps) {
        const int px = UiLayout::kMapOffsetX + trap.tile.x * ts;
        const int py = UiLayout::kMapOffsetY + trap.tile.y * ts;

        if (trap.phase == TrapPhase::Inactive) {
            DrawRectangle(px + 6, py + 6, ts - 12, ts - 12, Color{70, 65, 75, 180});
        } else if (trap.phase == TrapPhase::Warning) {
            DrawRectangle(px + 2, py + 2, ts - 4, ts - 4, Color{235, 175, 40, 160});
            DrawRectangleLines(px + 2, py + 2, ts - 4, ts - 4, YELLOW);
            DrawText("!", px + 13, py + 6, 20, BLACK);
        } else {
            DrawRectangle(px + 1, py + 1, ts - 2, ts - 2, Color{225, 45, 55, 230});
            DrawLine(px + 4, py + 4, px + ts - 4, py + ts - 4, WHITE);
            DrawLine(px + ts - 4, py + 4, px + 4, py + ts - 4, WHITE);
        }
    }

    // Itens
    for (const Item& item : ws.items) {
        if (item.consumed) {
            continue;
        }
        const int cx = UiLayout::kMapOffsetX + static_cast<int>(item.pos.x * ts);
        const int cy = UiLayout::kMapOffsetY + static_cast<int>(item.pos.y * ts);
        const Color col = (item.origin == ItemOrigin::Temporal)
                              ? Color{80, 235, 255, 255}
                              : Color{80, 215, 120, 255};
        DrawCircle(cx, cy, 7.0f, col);
        DrawCircleLines(cx, cy, 9.0f, WHITE);
        DrawText("+", cx - 4, cy - 7, 14, BLACK);
    }

    // Inimigos
    for (const Enemy& e : ws.enemies) {
        if (!e.alive) {
            continue;
        }
        const int cx = UiLayout::kMapOffsetX + static_cast<int>(e.pos.x * ts);
        const int cy = UiLayout::kMapOffsetY + static_cast<int>(e.pos.y * ts);
        if (e.type == EnemyType::Guardian) {
            DrawCircle(cx, cy, 13.0f, Color{185, 55, 110, 255});
            DrawCircleLines(cx, cy, 14.0f, Color{255, 210, 90, 255});
            drawHealthBar(cx - 16, cy - 22, 32, 5, e.hp, e.maxHp, RED);
        } else {
            DrawRectangle(cx - 9, cy - 9, 18, 18, Color{220, 105, 55, 255});
            DrawRectangleLines(cx - 9, cy - 9, 18, 18, Color{255, 190, 140, 255});
            drawHealthBar(cx - 12, cy - 17, 24, 4, e.hp, e.maxHp, ORANGE);
        }
    }

    // Herói
    const Hero& h = ws.hero;
    const int hx = UiLayout::kMapOffsetX + static_cast<int>(h.pos.x * ts);
    const int hy = UiLayout::kMapOffsetY + static_cast<int>(h.pos.y * ts);
    const Color heroColor = (h.hp <= Config::kHeroFleeHpThreshold)
                                ? Color{255, 120, 120, 255}
                                : Color{90, 175, 255, 255};
    DrawCircle(hx, hy, 10.0f, heroColor);
    DrawCircleLines(hx, hy, 11.0f, WHITE);
    drawHealthBar(hx - 14, hy - 19, 28, 5, h.hp, h.maxHp,
                  h.hp <= Config::kHeroFleeHpThreshold ? RED : GREEN);
}

void drawHud(const Session& session) {
    const int hx = UiLayout::kHudX;
    DrawRectangle(hx, 0, UiLayout::kHudWidth, UiLayout::kWindowHeight, Color{18, 20, 26, 255});
    DrawLine(hx, 0, hx, UiLayout::kWindowHeight, Color{65, 72, 90, 255});

    int y = 16;
    DrawText("CHRONOS", hx + 16, y, 24, Color{120, 220, 255, 255});
    y += 26;
    DrawText("Ecos do Tempo (MVP)", hx + 16, y, 14, Color{170, 180, 195, 255});
    y += 28;

    char buf[128];
    std::snprintf(buf, sizeof(buf), "Ciclo: %d / %d", session.currentLoop(), Config::kMaxLoops);
    DrawText(buf, hx + 16, y, 18, WHITE);
    y += 26;

    std::snprintf(buf, sizeof(buf), "Cristais: %d", session.crystals());
    DrawText(buf, hx + 16, y, 20, Color{110, 235, 255, 255});
    y += 30;

    const Hero& hero = session.world().hero;
    std::snprintf(buf, sizeof(buf), "Heroi HP: %d / %d", hero.hp, hero.maxHp);
    DrawText(buf, hx + 16, y, 16, hero.hp <= Config::kHeroFleeHpThreshold ? RED : WHITE);
    y += 20;
    drawHealthBar(hx + 16, y, UiLayout::kHudWidth - 32, 12, hero.hp, hero.maxHp,
                  hero.hp <= Config::kHeroFleeHpThreshold ? RED : GREEN);
    y += 22;

    DrawText("Intencao:", hx + 16, y, 14, Color{160, 170, 185, 255});
    y += 18;
    DrawText(hero.intent.c_str(), hx + 16, y, 14, Color{235, 235, 200, 255});
    y += 26;

    const char* modeText = "Normal (1x)";
    Color modeColor = WHITE;
    if (session.timeMode() == TimeMode::Paused) {
        modeText = "PAUSADO";
        modeColor = YELLOW;
    } else if (session.timeMode() == TimeMode::FastForward) {
        modeText = "ACELERADO (2x)";
        modeColor = Color{130, 255, 160, 255};
    }
    std::snprintf(buf, sizeof(buf), "Fluxo: %s", modeText);
    DrawText(buf, hx + 16, y, 16, modeColor);
    y += 24;

    const float histSec = session.history().availableRewindSeconds();
    std::snprintf(buf, sizeof(buf), "Historico: %.1f / 10.0 s", histSec);
    DrawText(buf, hx + 16, y, 14, WHITE);
    y += 18;
    drawHealthBar(hx + 16, y, UiLayout::kHudWidth - 32, 10,
                  static_cast<int>(histSec * 10.0f), 100, Color{130, 195, 255, 255});
    y += 24;

    // Botões clicáveis
    const int bx = hx + 16;
    const int bw = UiLayout::kHudWidth - 32;
    const int bh = 34;

    auto drawBtn = [&](int by, const char* label, Color bg) {
        DrawRectangle(bx, by, bw, bh, bg);
        DrawRectangleLines(bx, by, bw, bh, Color{140, 150, 170, 255});
        DrawText(label, bx + 10, by + 9, 14, WHITE);
    };

    drawBtn(355, session.timeMode() == TimeMode::Paused ? "[Espaco] Retomar (0)" : "[Espaco] Pausar (1)",
            Color{45, 55, 75, 255});
    drawBtn(397, session.timeMode() == TimeMode::FastForward ? "[F] Normal (0)" : "[F] Acelerar 2x (1)",
            Color{45, 65, 60, 255});
    drawBtn(439, "[R] Rewind ate 10s (3)",
            session.history().canRewind() && session.crystals() >= Config::kCostRewind
                ? Color{55, 55, 95, 255}
                : Color{38, 38, 45, 255});
    drawBtn(481, session.screen() == ScreenState::DeathDecision ? "[Enter] Aceitar Ciclo" : "[N] Nova Expedicao",
            Color{65, 45, 50, 255});

    // Feedback
    DrawRectangle(hx + 12, 530, UiLayout::kHudWidth - 24, 94, Color{26, 28, 36, 255});
    DrawRectangleLines(hx + 12, 530, UiLayout::kHudWidth - 24, 94, Color{70, 75, 90, 255});
    DrawText("Status:", hx + 20, 538, 13, Color{160, 170, 185, 255});
    DrawText(session.lastFeedback().c_str(), hx + 20, 558, 13,
             session.lastFeedbackIsError() ? Color{255, 130, 130, 255} : Color{160, 240, 180, 255});
}

void drawOverlays(const Session& session, TileCoord hoveredTile, bool hasHoverTile) {
    const int ts = UiLayout::kTileSize;

    // Cursor de poção temporal durante pausa
    if (session.screen() == ScreenState::Playing && session.timeMode() == TimeMode::Paused) {
        DrawRectangle(0, 0, UiLayout::kMapWidthPx, UiLayout::kMapHeightPx, Color{20, 30, 55, 55});
        DrawText("PAUSADO - Clique no mapa para colocar Pocao Temporal (-2 cristais)",
                 16, 12, 16, YELLOW);

        if (hasHoverTile) {
            const CommandResult check = session.canPlacePotionAt(hoveredTile);
            const int px = hoveredTile.x * ts;
            const int py = hoveredTile.y * ts;
            const Color hl = check.success ? Color{80, 240, 140, 110} : Color{240, 70, 70, 110};
            const Color border = check.success ? GREEN : RED;
            DrawRectangle(px, py, ts, ts, hl);
            DrawRectangleLines(px, py, ts, ts, border);
        }
    }

    auto drawCenterModal = [&](const char* title, const char* subtitle, Color titleColor) {
        DrawRectangle(0, 0, UiLayout::kMapWidthPx, UiLayout::kMapHeightPx, Color{10, 12, 18, 180});
        const int mw = 560;
        const int mh = 200;
        const int mx = (UiLayout::kMapWidthPx - mw) / 2;
        const int my = (UiLayout::kMapHeightPx - mh) / 2;
        DrawRectangle(mx, my, mw, mh, Color{24, 28, 38, 245});
        DrawRectangleLines(mx, my, mw, mh, titleColor);
        DrawText(title, mx + 28, my + 32, 28, titleColor);
        DrawText(subtitle, mx + 28, my + 84, 18, WHITE);
    };

    if (session.screen() == ScreenState::Title) {
        drawCenterModal("CHRONOS - Ecos do Tempo",
                        "Voce controla o tempo, nao o heroi.\nPressione [Enter] para iniciar a expedicao.",
                        Color{110, 230, 255, 255});
    } else if (session.screen() == ScreenState::DeathDecision) {
        drawCenterModal("O HEROI CAIU!",
                        "Pressione [R] para Rewind (-3 cristais)\nou [Enter] para aceitar novo ciclo.",
                        Color{255, 110, 110, 255});
    } else if (session.screen() == ScreenState::Victory) {
        drawCenterModal("VITORIA!",
                        "O Guardiao da Maldicao foi derrotado!\nPressione [Enter] para jogar novamente.",
                        Color{120, 255, 150, 255});
    } else if (session.screen() == ScreenState::Defeat) {
        drawCenterModal("DERROTA DEFINITIVA",
                        "Os 3 ciclos da expedicao terminaram.\nPressione [Enter] para nova expedicao.",
                        RED);
    }
}

} // namespace

void Renderer::draw(const Session& session, TileCoord hoveredTile, bool hasHoverTile) {
    BeginDrawing();
    ClearBackground(Color{15, 17, 22, 255});

    drawMap(session);
    drawEntities(session);
    drawOverlays(session, hoveredTile, hasHoverTile);
    drawHud(session);

    EndDrawing();
}

} // namespace chronos
