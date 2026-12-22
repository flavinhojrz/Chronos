#include "presentation/Renderer.hpp"

#include "core/Config.hpp"
#include "presentation/Input.hpp"

#include "raylib.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace chronos {

namespace {

bool isHovered(Vector2 m, float x, float y, float w, float h) {
    return m.x >= x && m.x <= x + w && m.y >= y && m.y <= y + h;
}

void drawPanel(float x, float y, float w, float h, Color bg, Color border) {
    const Rectangle r{x, y, w, h};
    DrawRectangleRounded(r, 0.08f, 6, bg);
    DrawRectangleRoundedLinesEx(r, 0.08f, 6, 1.5f, border);
}

void drawBar(float x, float y, float w, float h, float ratio, Color fill, Color bg, Color border) {
    const float clamped = std::clamp(ratio, 0.0f, 1.0f);
    DrawRectangleRounded(Rectangle{x, y, w, h}, 0.4f, 4, bg);
    if (clamped > 0.01f) {
        DrawRectangleRounded(Rectangle{x, y, w * clamped, h}, 0.4f, 4, fill);
    }
    DrawRectangleRoundedLinesEx(Rectangle{x, y, w, h}, 0.4f, 4, 1.0f, border);
}

void drawCrystalIcon(int cx, int cy, int size, Color col) {
    const Vector2 top{static_cast<float>(cx), static_cast<float>(cy - size)};
    const Vector2 right{static_cast<float>(cx + size * 0.7f), static_cast<float>(cy)};
    const Vector2 bottom{static_cast<float>(cx), static_cast<float>(cy + size)};
    const Vector2 left{static_cast<float>(cx - size * 0.7f), static_cast<float>(cy)};
    DrawTriangle(top, left, right, col);
    DrawTriangle(bottom, right, left, Color{static_cast<unsigned char>(col.r * 0.7f),
                                            static_cast<unsigned char>(col.g * 0.85f),
                                            col.b, col.a});
    DrawLineV(top, right, WHITE);
    DrawLineV(top, left, WHITE);
    DrawLineV(bottom, right, Color{180, 245, 255, 200});
    DrawLineV(bottom, left, Color{180, 245, 255, 200});
}

void drawPotionSprite(int cx, int cy, bool temporal) {
    const Color liquid = temporal ? Color{70, 235, 255, 255} : Color{75, 215, 115, 255};
    const Color glow = temporal ? Color{70, 235, 255, 70} : Color{75, 215, 115, 50};
    DrawCircle(cx, cy, 12.0f, glow);
    // Frasco
    DrawCircle(cx, cy + 2, 7.0f, liquid);
    DrawRectangle(cx - 3, cy - 8, 6, 5, Color{200, 215, 230, 230});
    DrawRectangle(cx - 4, cy - 10, 8, 3, Color{185, 130, 75, 255}); // Rolha
    DrawCircleLines(cx, cy + 2, 7.5f, WHITE);
    DrawCircle(cx - 2, cy, 2.0f, Color{255, 255, 255, 200}); // Brilho
}

void drawWrappedText(const std::string& text, int x, int y, int maxWidth, int fontSize, Color color) {
    std::string line;
    std::string word;
    int curY = y;
    for (std::size_t i = 0; i <= text.size(); ++i) {
        const char c = (i < text.size()) ? text[i] : ' ';
        if (c == ' ' || c == '\n' || i == text.size()) {
            const std::string candidate = line.empty() ? word : (line + " " + word);
            if (!line.empty() && MeasureText(candidate.c_str(), fontSize) > maxWidth) {
                DrawText(line.c_str(), x, curY, fontSize, color);
                curY += fontSize + 4;
                line = word;
            } else {
                line = candidate;
            }
            word.clear();
            if (c == '\n') {
                DrawText(line.c_str(), x, curY, fontSize, color);
                curY += fontSize + 4;
                line.clear();
            }
        } else {
            word.push_back(c);
        }
    }
    if (!line.empty()) {
        DrawText(line.c_str(), x, curY, fontSize, color);
    }
}

void drawMap(const Session& session) {
    const TileMap& map = session.map();
    const int ts = UiLayout::kTileSize;
    const float timeSec = static_cast<float>(GetTime());

    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            const int px = UiLayout::kMapOffsetX + x * ts;
            const int py = UiLayout::kMapOffsetY + y * ts;
            const TileType tt = map.at(x, y);
            const bool checker = ((x + y) % 2) == 0;

            if (tt == TileType::Wall) {
                DrawRectangle(px, py, ts, ts, Color{18, 20, 27, 255});
                DrawRectangle(px + 2, py + 2, ts - 4, ts - 6, Color{34, 38, 50, 255});
                DrawLine(px + 2, py + 2, px + ts - 3, py + 2, Color{56, 62, 78, 255});
                DrawRectangle(px + 2, py + ts - 5, ts - 4, 3, Color{22, 24, 32, 255});
            } else if (tt == TileType::Sanctuary || tt == TileType::Spawn) {
                const Color base = checker ? Color{22, 58, 70, 255} : Color{26, 66, 78, 255};
                DrawRectangle(px, py, ts, ts, base);
                DrawRectangleLines(px, py, ts, ts, Color{40, 105, 120, 110});
                if (tt == TileType::Spawn) {
                    const float pulse = 9.0f + 1.5f * std::sin(timeSec * 2.5f);
                    DrawCircleLines(px + ts / 2, py + ts / 2, pulse, Color{110, 235, 245, 200});
                    DrawCircle(px + ts / 2, py + ts / 2, 3.5f, Color{140, 245, 255, 220});
                }
            } else if (tt == TileType::BossGoal) {
                DrawRectangle(px, py, ts, ts, Color{62, 24, 36, 255});
                DrawRectangleLines(px + 3, py + 3, ts - 6, ts - 6, Color{225, 175, 75, 210});
                DrawCircleLines(px + ts / 2, py + ts / 2, 7.0f, Color{240, 190, 90, 180});
            } else if (tt == TileType::TrapFloor) {
                DrawRectangle(px, py, ts, ts, Color{40, 34, 42, 255});
                DrawRectangleLines(px, py, ts, ts, Color{70, 50, 60, 150});
            } else {
                const Color floorCol = checker ? Color{33, 37, 47, 255} : Color{36, 40, 51, 255};
                DrawRectangle(px, py, ts, ts, floorCol);
                DrawRectangleLines(px, py, ts, ts, Color{26, 29, 37, 90});
            }
        }
    }
}

void drawEntities(const Session& session) {
    const WorldState& ws = session.world();
    const int ts = UiLayout::kTileSize;
    const float timeSec = static_cast<float>(GetTime());

    // Armadilhas
    for (const Trap& trap : ws.traps) {
        const int px = UiLayout::kMapOffsetX + trap.tile.x * ts;
        const int py = UiLayout::kMapOffsetY + trap.tile.y * ts;

        if (trap.phase == TrapPhase::Inactive) {
            DrawRectangle(px + 6, py + 6, ts - 12, ts - 12, Color{58, 54, 65, 210});
            DrawRectangleLines(px + 6, py + 6, ts - 12, ts - 12, Color{95, 85, 105, 180});
        } else if (trap.phase == TrapPhase::Warning) {
            const float blink = 0.55f + 0.45f * std::sin(timeSec * 14.0f);
            const unsigned char alpha = static_cast<unsigned char>(130 + 90 * blink);
            DrawRectangle(px + 2, py + 2, ts - 4, ts - 4, Color{235, 170, 35, alpha});
            DrawRectangleLinesEx(Rectangle{static_cast<float>(px + 2), static_cast<float>(py + 2),
                                           static_cast<float>(ts - 4), static_cast<float>(ts - 4)},
                                 2.0f, YELLOW);
            DrawText("!", px + 13, py + 6, 20, BLACK);
        } else {
            DrawRectangle(px + 1, py + 1, ts - 2, ts - 2, Color{225, 40, 55, 235});
            DrawLineEx(Vector2{static_cast<float>(px + 5), static_cast<float>(py + 5)},
                       Vector2{static_cast<float>(px + ts - 5), static_cast<float>(py + ts - 5)},
                       3.0f, WHITE);
            DrawLineEx(Vector2{static_cast<float>(px + ts - 5), static_cast<float>(py + 5)},
                       Vector2{static_cast<float>(px + 5), static_cast<float>(py + ts - 5)},
                       3.0f, WHITE);
        }
    }

    // Itens
    for (const Item& item : ws.items) {
        if (item.consumed) {
            continue;
        }
        const int cx = UiLayout::kMapOffsetX + static_cast<int>(item.pos.x * ts);
        const int cy = UiLayout::kMapOffsetY + static_cast<int>(item.pos.y * ts);
        drawPotionSprite(cx, cy, item.origin == ItemOrigin::Temporal);
    }

    // Inimigos
    for (const Enemy& e : ws.enemies) {
        if (!e.alive) {
            continue;
        }
        const int cx = UiLayout::kMapOffsetX + static_cast<int>(e.pos.x * ts);
        const int cy = UiLayout::kMapOffsetY + static_cast<int>(e.pos.y * ts);
        if (e.type == EnemyType::Guardian) {
            DrawCircle(cx, cy + 2, 14.0f, Color{0, 0, 0, 90}); // Sombra
            DrawCircle(cx, cy, 13.0f, Color{155, 40, 95, 255});
            DrawCircle(cx, cy, 7.0f, Color{220, 75, 135, 255});
            DrawCircleLines(cx, cy, 14.0f, Color{255, 205, 85, 255});
            // Chifres/coroa
            DrawTriangle(Vector2{static_cast<float>(cx - 10), static_cast<float>(cy - 8)},
                         Vector2{static_cast<float>(cx - 4), static_cast<float>(cy - 13)},
                         Vector2{static_cast<float>(cx - 12), static_cast<float>(cy - 17)},
                         Color{255, 205, 85, 255});
            DrawTriangle(Vector2{static_cast<float>(cx + 10), static_cast<float>(cy - 8)},
                         Vector2{static_cast<float>(cx + 12), static_cast<float>(cy - 17)},
                         Vector2{static_cast<float>(cx + 4), static_cast<float>(cy - 13)},
                         Color{255, 205, 85, 255});
            drawBar(static_cast<float>(cx - 18), static_cast<float>(cy - 24), 36.0f, 5.0f,
                    static_cast<float>(e.hp) / static_cast<float>(e.maxHp),
                    Color{235, 65, 85, 255}, Color{25, 25, 32, 220}, Color{220, 180, 90, 200});
        } else {
            DrawRectangle(cx - 9, cy - 7, 18, 18, Color{0, 0, 0, 80}); // Sombra
            DrawRectangleRounded(Rectangle{static_cast<float>(cx - 9), static_cast<float>(cy - 9), 18.0f, 18.0f},
                                 0.25f, 4, Color{215, 95, 45, 255});
            DrawCircle(cx, cy, 4.0f, Color{255, 200, 110, 255});
            DrawRectangleRoundedLinesEx(Rectangle{static_cast<float>(cx - 9), static_cast<float>(cy - 9), 18.0f, 18.0f},
                                        0.25f, 4, 1.5f, Color{255, 185, 130, 255});
            drawBar(static_cast<float>(cx - 12), static_cast<float>(cy - 17), 24.0f, 4.0f,
                    static_cast<float>(e.hp) / static_cast<float>(e.maxHp),
                    ORANGE, Color{25, 25, 32, 220}, Color{180, 150, 130, 180});
        }
    }

    // Herói
    const Hero& h = ws.hero;
    const int hx = UiLayout::kMapOffsetX + static_cast<int>(h.pos.x * ts);
    const int hy = UiLayout::kMapOffsetY + static_cast<int>(h.pos.y * ts);
    const bool criticalHp = h.hp > 0 && h.hp <= Config::kHeroFleeHpThreshold;

    if (criticalHp) {
        const float ring = 13.0f + 2.5f * std::sin(timeSec * 10.0f);
        DrawCircleLines(hx, hy, ring, Color{255, 70, 70, 220});
    }
    DrawCircle(hx, hy + 2, 10.5f, Color{0, 0, 0, 95}); // Sombra
    const Color bodyCol = (h.state == HeroState::Dead)
                              ? Color{110, 110, 120, 255}
                              : (criticalHp ? Color{230, 95, 105, 255} : Color{75, 165, 255, 255});
    DrawCircle(hx, hy, 10.0f, bodyCol);
    DrawCircle(hx, hy - 2, 5.0f, Color{215, 240, 255, 230}); // Elmo/visor
    DrawCircleLines(hx, hy, 10.5f, WHITE);
    drawBar(static_cast<float>(hx - 15), static_cast<float>(hy - 19), 30.0f, 5.0f,
            static_cast<float>(h.hp) / static_cast<float>(h.maxHp),
            criticalHp ? RED : Color{80, 225, 120, 255}, Color{22, 24, 30, 230}, WHITE);
}

void drawHud(const Session& session) {
    const int hx = UiLayout::kHudX;
    const Vector2 mouse = GetMousePosition();
    char buf[128];

    // Fundo do painel lateral
    DrawRectangle(hx, 0, UiLayout::kHudWidth, UiLayout::kWindowHeight, Color{15, 18, 25, 255});
    DrawLineEx(Vector2{static_cast<float>(hx), 0.0f},
               Vector2{static_cast<float>(hx), static_cast<float>(UiLayout::kWindowHeight)},
               2.0f, Color{55, 65, 85, 255});

    // Cabeçalho
    DrawText("CHRONOS", hx + 16, 14, 24, Color{110, 225, 255, 255});
    DrawText("Ecos do Tempo", hx + 16, 40, 13, Color{155, 168, 188, 255});

    // Pill de Ciclo
    std::snprintf(buf, sizeof(buf), "Ciclo %d/%d", session.currentLoop(), Config::kMaxLoops);
    drawPanel(static_cast<float>(hx + 188), 16.0f, 92.0f, 28.0f,
              Color{28, 35, 48, 255}, Color{85, 110, 145, 255});
    DrawText(buf, hx + 198, 23, 14, WHITE);

    // Card de Cristais
    drawPanel(static_cast<float>(hx + 14), 64.0f, static_cast<float>(UiLayout::kHudWidth - 28), 42.0f,
              Color{22, 30, 42, 255}, Color{65, 120, 150, 255});
    drawCrystalIcon(hx + 34, 85, 10, Color{95, 235, 255, 255});
    std::snprintf(buf, sizeof(buf), "Cristais: %d", session.crystals());
    DrawText(buf, hx + 52, 76, 19, Color{140, 240, 255, 255});

    // Card do Herói
    drawPanel(static_cast<float>(hx + 14), 116.0f, static_cast<float>(UiLayout::kHudWidth - 28), 108.0f,
              Color{22, 26, 35, 255}, Color{58, 66, 86, 255});
    const Hero& hero = session.world().hero;
    const bool critical = hero.hp > 0 && hero.hp <= Config::kHeroFleeHpThreshold;
    std::snprintf(buf, sizeof(buf), "Heroi HP: %d / %d", hero.hp, hero.maxHp);
    DrawText(buf, hx + 24, 126, 16, critical ? Color{255, 110, 110, 255} : WHITE);
    drawBar(static_cast<float>(hx + 24), 148.0f, static_cast<float>(UiLayout::kHudWidth - 48), 12.0f,
            static_cast<float>(hero.hp) / static_cast<float>(hero.maxHp),
            critical ? RED : Color{75, 215, 120, 255}, Color{14, 16, 22, 255}, Color{100, 115, 140, 255});

    DrawText("Intencao atual:", hx + 24, 168, 13, Color{145, 158, 178, 255});
    drawWrappedText(hero.intent, hx + 24, 185, UiLayout::kHudWidth - 48, 14, Color{240, 232, 185, 255});

    // Card do Fluxo Temporal & Histórico
    drawPanel(static_cast<float>(hx + 14), 234.0f, static_cast<float>(UiLayout::kHudWidth - 28), 98.0f,
              Color{22, 26, 35, 255}, Color{58, 66, 86, 255});

    const char* modeText = "Normal (1x)";
    Color modeColor = Color{210, 225, 245, 255};
    if (session.timeMode() == TimeMode::Paused) {
        modeText = "PAUSADO";
        modeColor = YELLOW;
    } else if (session.timeMode() == TimeMode::FastForward) {
        modeText = "ACELERADO (2x)";
        modeColor = Color{110, 245, 155, 255};
    }
    std::snprintf(buf, sizeof(buf), "Fluxo: %s", modeText);
    DrawText(buf, hx + 24, 244, 15, modeColor);

    const float histSec = session.history().availableRewindSeconds();
    std::snprintf(buf, sizeof(buf), "Historico: %.1f / 10.0 s", histSec);
    DrawText(buf, hx + 24, 270, 13, Color{190, 205, 225, 255});

    const float barX = static_cast<float>(hx + 24);
    const float barW = static_cast<float>(UiLayout::kHudWidth - 48);
    drawBar(barX, 290.0f, barW, 12.0f, histSec / 10.0f,
            session.history().canRewind() ? Color{100, 195, 255, 255} : Color{95, 110, 130, 255},
            Color{14, 16, 22, 255}, Color{95, 115, 140, 255});
    // Marcador do mínimo de 1.0 s para Rewind
    const float minX = barX + barW * 0.1f;
    DrawLineEx(Vector2{minX, 288.0f}, Vector2{minX, 304.0f}, 2.0f, YELLOW);
    DrawText(session.history().canRewind() ? "Rewind pronto" : "Minimo 1.0s p/ Rewind",
             hx + 24, 308, 12,
             session.history().canRewind() ? Color{130, 220, 255, 255} : Color{150, 155, 170, 255});

    // Botões interativos
    auto drawBtn = [&](float by, const char* leftLabel, const char* costLabel,
                       bool enabled, Color baseBg, Color activeBorder) {
        const bool hover = isHovered(mouse, UiLayout::kBtnX, by, UiLayout::kBtnW, UiLayout::kBtnH);
        Color bg = enabled ? baseBg : Color{28, 30, 38, 255};
        if (enabled && hover) {
            bg = Color{static_cast<unsigned char>(std::min(255, bg.r + 22)),
                       static_cast<unsigned char>(std::min(255, bg.g + 22)),
                       static_cast<unsigned char>(std::min(255, bg.b + 28)), 255};
        }
        const Color border = enabled ? (hover ? WHITE : activeBorder) : Color{60, 64, 75, 255};
        drawPanel(UiLayout::kBtnX, by, UiLayout::kBtnW, UiLayout::kBtnH, bg, border);
        DrawText(leftLabel, static_cast<int>(UiLayout::kBtnX) + 12, static_cast<int>(by) + 10, 14,
                 enabled ? WHITE : Color{125, 130, 145, 255});
        const int cw = MeasureText(costLabel, 13);
        DrawText(costLabel, static_cast<int>(UiLayout::kBtnX + UiLayout::kBtnW) - cw - 12,
                 static_cast<int>(by) + 10, 13,
                 enabled ? Color{140, 235, 255, 255} : Color{110, 115, 125, 255});
    };

    const bool playing = session.screen() == ScreenState::Playing;
    const bool paused = session.timeMode() == TimeMode::Paused;
    const bool fast = session.timeMode() == TimeMode::FastForward;

    drawBtn(UiLayout::kBtnPauseY,
            paused ? "[Espaco] Retomar" : "[Espaco] Pausar",
            paused ? "Gratis" : "-1 cr",
            playing && (paused || session.crystals() >= Config::kCostPause),
            Color{38, 52, 76, 255}, Color{95, 145, 210, 255});

    drawBtn(UiLayout::kBtnFastY,
            fast ? "[F] Velocidade 1x" : "[F] Acelerar 2x",
            fast ? "Gratis" : "-1 cr",
            playing && !paused && (fast || session.crystals() >= Config::kCostFastForward),
            Color{36, 64, 58, 255}, Color{85, 180, 140, 255});

    drawBtn(UiLayout::kBtnRewindY,
            "[R] Rewind (10s)",
            "-3 cr",
            (playing || session.screen() == ScreenState::DeathDecision) &&
                session.history().canRewind() && session.crystals() >= Config::kCostRewind,
            Color{48, 48, 88, 255}, Color{130, 130, 225, 255});

    drawBtn(UiLayout::kBtnActionY,
            session.screen() == ScreenState::DeathDecision ? "[Enter] Aceitar Ciclo" : "[N] Nova Expedicao",
            "0 cr",
            true,
            Color{68, 42, 48, 255}, Color{175, 95, 105, 255});

    // Painel de Status / Feedback com quebra de linha
    drawPanel(static_cast<float>(hx + 14), 516.0f, static_cast<float>(UiLayout::kHudWidth - 28), 110.0f,
              Color{20, 22, 30, 255},
              session.lastFeedbackIsError() ? Color{170, 75, 75, 255} : Color{65, 95, 80, 255});
    DrawText("Registro:", hx + 24, 524, 12, Color{145, 155, 175, 255});
    drawWrappedText(session.lastFeedback(), hx + 24, 542, UiLayout::kHudWidth - 48, 13,
                    session.lastFeedbackIsError() ? Color{255, 145, 145, 255} : Color{165, 240, 190, 255});
}

void drawOverlays(const Session& session, TileCoord hoveredTile, bool hasHoverTile) {
    const int ts = UiLayout::kTileSize;

    // Sobreposição de pausa + cursor de poção
    if (session.screen() == ScreenState::Playing && session.timeMode() == TimeMode::Paused) {
        DrawRectangle(0, 0, UiLayout::kMapWidthPx, UiLayout::kMapHeightPx, Color{18, 28, 52, 50});
        drawPanel(14.0f, 10.0f, 595.0f, 32.0f, Color{16, 20, 30, 225}, YELLOW);
        DrawText("PAUSADO - Clique em um tile livre para Pocao Temporal (-2 cristais)",
                 26, 18, 15, YELLOW);

        if (hasHoverTile) {
            const CommandResult check = session.canPlacePotionAt(hoveredTile);
            const int px = hoveredTile.x * ts;
            const int py = hoveredTile.y * ts;
            const Color hl = check.success ? Color{70, 240, 140, 110} : Color{240, 65, 65, 110};
            const Color border = check.success ? GREEN : RED;
            DrawRectangle(px, py, ts, ts, hl);
            DrawRectangleLinesEx(Rectangle{static_cast<float>(px), static_cast<float>(py),
                                           static_cast<float>(ts), static_cast<float>(ts)},
                                 2.0f, border);

            // Tooltip próximo ao cursor
            const int tipW = MeasureText(check.message.c_str(), 13) + 18;
            const int tipX = std::min(px + ts + 6, UiLayout::kMapWidthPx - tipW - 8);
            const int tipY = std::max(48, py - 6);
            drawPanel(static_cast<float>(tipX), static_cast<float>(tipY),
                      static_cast<float>(tipW), 26.0f,
                      Color{16, 18, 26, 235}, border);
            DrawText(check.message.c_str(), tipX + 9, tipY + 6, 13,
                     check.success ? Color{150, 255, 180, 255} : Color{255, 150, 150, 255});
        }
    }

    auto drawCenterModal = [&](const char* title, const char* subtitle, Color accent, bool showLegend) {
        DrawRectangle(0, 0, UiLayout::kMapWidthPx, UiLayout::kMapHeightPx, Color{8, 10, 16, 185});
        const int mw = 600;
        const int mh = showLegend ? 280 : 195;
        const int mx = (UiLayout::kMapWidthPx - mw) / 2;
        const int my = (UiLayout::kMapHeightPx - mh) / 2;
        DrawRectangleRounded(Rectangle{static_cast<float>(mx + 6), static_cast<float>(my + 6),
                                       static_cast<float>(mw), static_cast<float>(mh)},
                             0.06f, 8, Color{0, 0, 0, 140});
        drawPanel(static_cast<float>(mx), static_cast<float>(my),
                  static_cast<float>(mw), static_cast<float>(mh),
                  Color{20, 24, 34, 248}, accent);
        DrawText(title, mx + 30, my + 28, 28, accent);
        DrawText(subtitle, mx + 30, my + 74, 17, WHITE);

        if (showLegend) {
            const int ly = my + 165;
            DrawLine(mx + 30, ly - 14, mx + mw - 30, ly - 14, Color{60, 70, 90, 255});
            DrawText("Legenda:", mx + 30, ly - 4, 14, Color{165, 178, 198, 255});

            DrawCircle(mx + 42, ly + 26, 8.0f, Color{75, 165, 255, 255});
            DrawText("Heroi (autonomo)", mx + 58, ly + 19, 14, WHITE);

            DrawRectangle(mx + 225, ly + 18, 15, 15, Color{215, 95, 45, 255});
            DrawText("Sentinela", mx + 248, ly + 19, 14, WHITE);

            DrawCircle(mx + 360, ly + 26, 9.0f, Color{155, 40, 95, 255});
            DrawText("Guardiao (Chefe)", mx + 378, ly + 19, 14, WHITE);

            drawPotionSprite(mx + 42, ly + 62, true);
            DrawText("Pocao (+30 HP)", mx + 58, ly + 55, 14, WHITE);

            DrawRectangle(mx + 225, ly + 54, 15, 15, Color{225, 40, 55, 235});
            DrawText("Armadilha", mx + 248, ly + 55, 14, WHITE);

            DrawRectangle(mx + 353, ly + 54, 15, 15, Color{26, 66, 78, 255});
            DrawText("Santuario (cura)", mx + 378, ly + 55, 14, WHITE);
        }
    };

    if (session.screen() == ScreenState::Title) {
        drawCenterModal("CHRONOS - Ecos do Tempo",
                        "Voce controla o tempo, nao o heroi.\nObserve, pause, retroceda e guie o destino com cristais.\n\nPressione [Enter] para iniciar a expedicao.",
                        Color{110, 230, 255, 255}, true);
    } else if (session.screen() == ScreenState::DeathDecision) {
        drawCenterModal("O HEROI CAIU!",
                        "Pressione [R] para voltar no tempo (-3 cristais)\nou [Enter] para aceitar um novo ciclo.",
                        Color{255, 105, 105, 255}, false);
    } else if (session.screen() == ScreenState::Victory) {
        drawCenterModal("VITORIA DA EXPEDICAO!",
                        "O Guardiao da Maldicao foi derrotado!\nPressione [Enter] para iniciar uma nova expedicao.",
                        Color{110, 245, 150, 255}, false);
    } else if (session.screen() == ScreenState::Defeat) {
        drawCenterModal("DERROTA DEFINITIVA",
                        "Os 3 ciclos da expedicao se encerraram.\nPressione [Enter] para tentar novamente.",
                        RED, false);
    }
}

} // namespace

void Renderer::draw(const Session& session, TileCoord hoveredTile, bool hasHoverTile) {
    BeginDrawing();
    ClearBackground(Color{12, 14, 20, 255});

    drawMap(session);
    drawEntities(session);
    drawOverlays(session, hoveredTile, hasHoverTile);
    drawHud(session);

    EndDrawing();
}

} // namespace chronos
