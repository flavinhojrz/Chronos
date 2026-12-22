#include "presentation/Renderer.hpp"

#include "core/Config.hpp"
#include "presentation/Input.hpp"

#include "raylib.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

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
    const Color glow = temporal ? Color{70, 235, 255, 75} : Color{75, 215, 115, 50};
    DrawCircle(cx, cy, 12.0f, glow);
    DrawCircle(cx, cy + 2, 7.0f, liquid);
    DrawRectangle(cx - 3, cy - 8, 6, 5, Color{200, 215, 230, 230});
    DrawRectangle(cx - 4, cy - 10, 8, 3, Color{185, 130, 75, 255});
    DrawCircleLines(cx, cy + 2, 7.5f, WHITE);
    DrawCircle(cx - 2, cy, 2.0f, Color{255, 255, 255, 200});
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

void drawMap(const Session& session, const PresentationSettings& settings) {
    const TileMap& map = session.map();
    const int ts = UiLayout::kTileSize;
    const float timeSec = static_cast<float>(GetTime());
    const bool hc = settings.highContrast;

    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            const int px = UiLayout::kMapOffsetX + x * ts;
            const int py = UiLayout::kMapOffsetY + y * ts;
            const TileType tt = map.at(x, y);
            const bool checker = ((x + y) % 2) == 0;

            if (tt == TileType::Wall) {
                DrawRectangle(px, py, ts, ts, hc ? Color{10, 10, 14, 255} : Color{18, 20, 27, 255});
                DrawRectangle(px + 2, py + 2, ts - 4, ts - 6, hc ? Color{48, 52, 68, 255} : Color{34, 38, 50, 255});
                DrawLine(px + 2, py + 2, px + ts - 3, py + 2, hc ? WHITE : Color{56, 62, 78, 255});
                DrawRectangle(px + 2, py + ts - 5, ts - 4, 3, Color{22, 24, 32, 255});
            } else if (tt == TileType::Sanctuary || tt == TileType::Spawn) {
                const Color base = hc ? Color{15, 78, 95, 255}
                                      : (checker ? Color{22, 58, 70, 255} : Color{26, 66, 78, 255});
                DrawRectangle(px, py, ts, ts, base);
                DrawRectangleLines(px, py, ts, ts, hc ? Color{120, 240, 255, 160} : Color{40, 105, 120, 110});
                if (tt == TileType::Spawn) {
                    const float pulse = 9.0f + 1.5f * std::sin(timeSec * 2.5f);
                    DrawCircleLines(px + ts / 2, py + ts / 2, pulse, Color{110, 235, 245, 210});
                    DrawCircle(px + ts / 2, py + ts / 2, 3.5f, Color{140, 245, 255, 220});
                }
            } else if (tt == TileType::Tavern) {
                DrawRectangle(px, py, ts, ts, Color{88, 60, 34, 255});
                DrawRectangleLines(px + 2, py + 2, ts - 4, ts - 4, Color{215, 165, 85, 220});
                DrawRectangle(px + 10, py + 11, 10, 12, Color{235, 195, 105, 230});
                DrawRectangleLines(px + 20, py + 14, 4, 6, Color{235, 195, 105, 230});
            } else if (tt == TileType::BossGoal) {
                DrawRectangle(px, py, ts, ts, hc ? Color{90, 20, 40, 255} : Color{62, 24, 36, 255});
                DrawRectangleLines(px + 3, py + 3, ts - 6, ts - 6, Color{225, 175, 75, 220});
                DrawCircleLines(px + ts / 2, py + ts / 2, 7.0f, Color{240, 190, 90, 190});
            } else if (tt == TileType::TrapFloor) {
                DrawRectangle(px, py, ts, ts, Color{40, 34, 42, 255});
                DrawRectangleLines(px, py, ts, ts, hc ? YELLOW : Color{70, 50, 60, 150});
            } else {
                const Color floorCol = hc ? (checker ? Color{26, 28, 34, 255} : Color{30, 32, 40, 255})
                                          : (checker ? Color{33, 37, 47, 255} : Color{36, 40, 51, 255});
                DrawRectangle(px, py, ts, ts, floorCol);
                DrawRectangleLines(px, py, ts, ts, hc ? Color{55, 60, 75, 130} : Color{26, 29, 37, 90});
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
        if (item.type == ItemType::StasisSeal) {
            const float pulse = 10.0f + 2.0f * std::sin(timeSec * 4.0f);
            DrawCircle(cx, cy, 11.0f, Color{130, 95, 255, 85});
            DrawCircleLines(cx, cy, pulse, Color{170, 140, 255, 240});
            DrawPoly(Vector2{static_cast<float>(cx), static_cast<float>(cy)}, 4, 7.0f, 0.0f,
                     Color{180, 130, 255, 255});
        } else {
            drawPotionSprite(cx, cy, item.origin == ItemOrigin::Temporal);
        }
    }

    // Inimigos
    for (const Enemy& e : ws.enemies) {
        if (!e.alive) {
            continue;
        }
        const int cx = UiLayout::kMapOffsetX + static_cast<int>(e.pos.x * ts);
        const int cy = UiLayout::kMapOffsetY + static_cast<int>(e.pos.y * ts);
        const bool hitFlash = e.hasTakenDamage && (ws.tick >= e.lastDamagedTick) && (ws.tick - e.lastDamagedTick <= 5);
        const bool atkPulse = e.hasAttacked && (ws.tick >= e.lastAttackTick) && (ws.tick - e.lastAttackTick <= 6);

        if (atkPulse) {
            DrawCircleLines(cx, cy, 18.0f, Color{255, 130, 80, 200});
        }

        if (e.type == EnemyType::Guardian) {
            DrawCircle(cx, cy + 2, 14.0f, Color{0, 0, 0, 90});
            DrawCircle(cx, cy, 13.0f, hitFlash ? WHITE : Color{155, 40, 95, 255});
            DrawCircle(cx, cy, 7.0f, hitFlash ? Color{255, 220, 220, 255} : Color{220, 75, 135, 255});
            DrawCircleLines(cx, cy, 14.0f, Color{255, 205, 85, 255});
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
        } else if (e.type == EnemyType::ShadowWatcher) {
            DrawCircle(cx, cy + 2, 10.0f, Color{0, 0, 0, 85});
            DrawPoly(Vector2{static_cast<float>(cx), static_cast<float>(cy)}, 3, 11.0f, 0.0f,
                     hitFlash ? WHITE : Color{115, 55, 175, 255});
            DrawCircle(cx, cy, 3.5f, Color{220, 150, 255, 255});
            DrawPolyLines(Vector2{static_cast<float>(cx), static_cast<float>(cy)}, 3, 11.5f, 0.0f,
                          Color{200, 150, 255, 255});
            drawBar(static_cast<float>(cx - 12), static_cast<float>(cy - 17), 24.0f, 4.0f,
                    static_cast<float>(e.hp) / static_cast<float>(e.maxHp),
                    Color{180, 110, 255, 255}, Color{25, 25, 32, 220}, Color{170, 140, 210, 180});
        } else {
            DrawRectangle(cx - 9, cy - 7, 18, 18, Color{0, 0, 0, 80});
            DrawRectangleRounded(Rectangle{static_cast<float>(cx - 9), static_cast<float>(cy - 9), 18.0f, 18.0f},
                                 0.25f, 4, hitFlash ? WHITE : Color{215, 95, 45, 255});
            DrawCircle(cx, cy, 4.0f, Color{255, 200, 110, 255});
            DrawRectangleRoundedLinesEx(Rectangle{static_cast<float>(cx - 9), static_cast<float>(cy - 9), 18.0f, 18.0f},
                                        0.25f, 4, 1.5f, Color{255, 185, 130, 255});
            drawBar(static_cast<float>(cx - 12), static_cast<float>(cy - 17), 24.0f, 4.0f,
                    static_cast<float>(e.hp) / static_cast<float>(e.maxHp),
                    ORANGE, Color{25, 25, 32, 220}, Color{180, 150, 130, 180});
        }

        if (e.stunnedTicks > 0) {
            DrawCircleLines(cx, cy, 15.0f, Color{150, 190, 255, 235});
            DrawText("ESTASE", cx - 20, cy + 14, 10, Color{170, 215, 255, 255});
        }

        // Número flutuante de dano recebido pelo inimigo
        if (e.hasTakenDamage && (ws.tick >= e.lastDamagedTick) && (ws.tick - e.lastDamagedTick <= 18)) {
            const int age = static_cast<int>(ws.tick - e.lastDamagedTick);
            char dmgBuf[16];
            std::snprintf(dmgBuf, sizeof(dmgBuf), "-%d", e.lastDamageTaken);
            DrawText(dmgBuf, cx - 8, cy - 30 - age / 2, 13, YELLOW);
        }
    }

    // Herói
    const Hero& h = ws.hero;
    const int hx = UiLayout::kMapOffsetX + static_cast<int>(h.pos.x * ts);
    const int hy = UiLayout::kMapOffsetY + static_cast<int>(h.pos.y * ts);
    const bool criticalHp = h.hp > 0 && h.hp <= Config::kHeroFleeHpThreshold;
    const bool heroHitFlash = h.hasTakenDamage && (ws.tick >= h.lastDamagedTick) && (ws.tick - h.lastDamagedTick <= 5);

    if (criticalHp) {
        const float ring = 13.0f + 2.5f * std::sin(timeSec * 10.0f);
        DrawCircleLines(hx, hy, ring, Color{255, 70, 70, 220});
    }

    // Arco de ataque do herói
    if (h.hasAttacked && (ws.tick >= h.lastAttackTick) && (ws.tick - h.lastAttackTick <= 6)) {
        const int tx = UiLayout::kMapOffsetX + static_cast<int>(h.lastAttackTargetPos.x * ts);
        const int ty = UiLayout::kMapOffsetY + static_cast<int>(h.lastAttackTargetPos.y * ts);
        DrawLineEx(Vector2{static_cast<float>(hx), static_cast<float>(hy)},
                   Vector2{static_cast<float>(tx), static_cast<float>(ty)},
                   3.5f, Color{150, 240, 255, 220});
        DrawCircleLines(tx, ty, 12.0f, WHITE);
    }

    DrawCircle(hx, hy + 2, 10.5f, Color{0, 0, 0, 95});
    Color bodyCol = (h.state == HeroState::Dead)
                        ? Color{110, 110, 120, 255}
                        : (criticalHp ? Color{230, 95, 105, 255} : Color{75, 165, 255, 255});
    if (heroHitFlash) {
        bodyCol = Color{255, 220, 220, 255};
    }
    DrawCircle(hx, hy, 10.0f, bodyCol);
    DrawCircle(hx, hy - 2, 5.0f, Color{215, 240, 255, 230});
    DrawCircleLines(hx, hy, 10.5f, WHITE);
    drawBar(static_cast<float>(hx - 15), static_cast<float>(hy - 19), 30.0f, 5.0f,
            static_cast<float>(h.hp) / static_cast<float>(h.maxHp),
            criticalHp ? RED : Color{80, 225, 120, 255}, Color{22, 24, 30, 230}, WHITE);

    // Popups de dano e cura do herói
    if (h.hasTakenDamage && (ws.tick >= h.lastDamagedTick) && (ws.tick - h.lastDamagedTick <= 18)) {
        const int age = static_cast<int>(ws.tick - h.lastDamagedTick);
        char dmgBuf[16];
        std::snprintf(dmgBuf, sizeof(dmgBuf), "-%d", h.lastDamageTaken);
        DrawText(dmgBuf, hx - 10, hy - 32 - age / 2, 14, Color{255, 95, 95, 255});
    }
    if (h.hasHealed && (ws.tick >= h.lastHealedTick) && (ws.tick - h.lastHealedTick <= 22)) {
        const int age = static_cast<int>(ws.tick - h.lastHealedTick);
        char healBuf[16];
        std::snprintf(healBuf, sizeof(healBuf), "+%d", h.lastHealAmount);
        DrawText(healBuf, hx + 6, hy - 30 - age / 2, 14, Color{110, 255, 150, 255});
    }
}

void drawHud(const Session& session, const PresentationSettings& settings) {
    const int hx = UiLayout::kHudX;
    const Vector2 mouse = GetMousePosition();
    char buf[128];

    DrawRectangle(hx, 0, UiLayout::kHudWidth, UiLayout::kWindowHeight, Color{15, 18, 25, 255});
    DrawLineEx(Vector2{static_cast<float>(hx), 0.0f},
               Vector2{static_cast<float>(hx), static_cast<float>(UiLayout::kWindowHeight)},
               2.0f, Color{55, 65, 85, 255});

    // Cabeçalho
    DrawText("CHRONOS", hx + 16, 12, 24, Color{110, 225, 255, 255});
    if (session.isCampaignMode()) {
        std::snprintf(buf, sizeof(buf), "V1.0 | Ato %d/3", session.campaignAct());
        DrawText(buf, hx + 16, 38, 12, Color{255, 210, 120, 255});
    } else {
        DrawText("Ecos do Tempo V1.0", hx + 16, 38, 12, Color{155, 168, 188, 255});
    }

    std::snprintf(buf, sizeof(buf), "Ciclo %d/%d", session.currentLoop(), Config::kMaxLoops);
    drawPanel(static_cast<float>(hx + 188), 14.0f, 92.0f, 28.0f,
              Color{28, 35, 48, 255}, Color{85, 110, 145, 255});
    DrawText(buf, hx + 198, 21, 14, WHITE);

    // Card de Cristais
    drawPanel(static_cast<float>(hx + 14), 60.0f, static_cast<float>(UiLayout::kHudWidth - 28), 40.0f,
              Color{22, 30, 42, 255}, Color{65, 120, 150, 255});
    drawCrystalIcon(hx + 34, 80, 10, Color{95, 235, 255, 255});
    std::snprintf(buf, sizeof(buf), "Cristais: %d", session.crystals());
    DrawText(buf, hx + 52, 71, 19, Color{140, 240, 255, 255});

    // Card do Herói
    drawPanel(static_cast<float>(hx + 14), 108.0f, static_cast<float>(UiLayout::kHudWidth - 28), 106.0f,
              Color{22, 26, 35, 255}, Color{58, 66, 86, 255});
    const Hero& hero = session.world().hero;
    const bool critical = hero.hp > 0 && hero.hp <= Config::kHeroFleeHpThreshold;
    std::snprintf(buf, sizeof(buf), "HP: %d/%d | Nv %d (%d XP)", hero.hp, hero.maxHp, hero.level, hero.xp);
    DrawText(buf, hx + 24, 117, 14, critical ? Color{255, 110, 110, 255} : WHITE);
    drawBar(static_cast<float>(hx + 24), 137.0f, static_cast<float>(UiLayout::kHudWidth - 48), 10.0f,
            static_cast<float>(hero.hp) / static_cast<float>(hero.maxHp),
            critical ? RED : Color{75, 215, 120, 255}, Color{14, 16, 22, 255}, Color{100, 115, 140, 255});

    std::snprintf(buf, sizeof(buf), "%s | Guardas %d/%d",
                  personalityName(hero.personality).c_str(),
                  session.world().questGuardsDefeated,
                  session.world().questGuardsTotal);
    DrawText(buf, hx + 24, 152, 12, Color{145, 185, 215, 255});
    drawWrappedText(hero.intent, hx + 24, 170, UiLayout::kHudWidth - 48, 13, Color{240, 232, 185, 255});

    // Card do Fluxo Temporal & Histórico
    drawPanel(static_cast<float>(hx + 14), 222.0f, static_cast<float>(UiLayout::kHudWidth - 28), 104.0f,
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
    DrawText(buf, hx + 24, 232, 15, modeColor);

    const float histSec = session.history().availableRewindSeconds();
    std::snprintf(buf, sizeof(buf), "Historico: %.1f / 10.0 s", histSec);
    DrawText(buf, hx + 24, 256, 13, Color{190, 205, 225, 255});

    const float barX = static_cast<float>(hx + 24);
    const float barW = static_cast<float>(UiLayout::kHudWidth - 48);
    drawBar(barX, 276.0f, barW, 12.0f, histSec / 10.0f,
            session.history().canRewind() ? Color{100, 195, 255, 255} : Color{95, 110, 130, 255},
            Color{14, 16, 22, 255}, Color{95, 115, 140, 255});
    const float minX = barX + barW * 0.1f;
    DrawLineEx(Vector2{minX, 274.0f}, Vector2{minX, 290.0f}, 2.0f, YELLOW);
    DrawText(session.history().canRewind() ? "Rewind pronto" : "Minimo 1.0s p/ Rewind",
             hx + 24, 295, 12,
             session.history().canRewind() ? Color{130, 220, 255, 255} : Color{150, 155, 170, 255});

    // Botões principais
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
        DrawText(leftLabel, static_cast<int>(UiLayout::kBtnX) + 12, static_cast<int>(by) + 9, 14,
                 enabled ? WHITE : Color{125, 130, 145, 255});
        const int cw = MeasureText(costLabel, 13);
        DrawText(costLabel, static_cast<int>(UiLayout::kBtnX + UiLayout::kBtnW) - cw - 12,
                 static_cast<int>(by) + 9, 13,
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

    // Barra de opções V0.2 ([M] Som, [C] Contraste, [I] Info)
    auto drawOpt = [&](float ox, const char* label, bool active) {
        const bool hover = isHovered(mouse, ox, UiLayout::kOptY, UiLayout::kOptW, UiLayout::kOptH);
        const Color bg = active ? Color{36, 54, 72, 255} : Color{25, 28, 36, 255};
        const Color border = hover ? WHITE : (active ? Color{100, 180, 230, 255} : Color{65, 70, 85, 255});
        drawPanel(ox, UiLayout::kOptY, UiLayout::kOptW, UiLayout::kOptH, bg, border);
        DrawText(label, static_cast<int>(ox) + 8, static_cast<int>(UiLayout::kOptY) + 7, 12, WHITE);
    };

    const char* volLabel = (settings.volumeLevel == 0) ? "[M] Mudo"
                         : (settings.volumeLevel == 1 ? "[M] Som 50%" : "[M] Som 100%");
    drawOpt(UiLayout::kBtnX, volLabel, settings.volumeLevel > 0);
    drawOpt(UiLayout::kBtnX + UiLayout::kOptW + 6.0f, "[C] Contrast", settings.highContrast);
    drawOpt(UiLayout::kBtnX + (UiLayout::kOptW + 6.0f) * 2.0f, "[I] Info", settings.showMetrics);

    // Painel de Status / Diário de eventos
    drawPanel(static_cast<float>(hx + 14), 526.0f, static_cast<float>(UiLayout::kHudWidth - 28), 100.0f,
              Color{20, 22, 30, 255},
              session.lastFeedbackIsError() ? Color{170, 75, 75, 255} : Color{65, 95, 80, 255});
    if (session.lastFeedbackIsError()) {
        DrawText("Aviso:", hx + 24, 534, 12, Color{255, 165, 165, 255});
        drawWrappedText(session.lastFeedback(), hx + 24, 552, UiLayout::kHudWidth - 48, 13,
                        Color{255, 145, 145, 255});
    } else {
        DrawText("Diario da Expedicao:", hx + 24, 534, 12, Color{145, 175, 200, 255});
        const auto& log = session.world().eventLog;
        const std::size_t startIdx = log.size() > 3 ? log.size() - 3 : 0;
        int ly = 552;
        for (std::size_t i = startIdx; i < log.size(); ++i) {
            DrawText(("- " + log[i]).c_str(), hx + 24, ly, 12,
                     (i + 1 == log.size()) ? Color{180, 245, 205, 255} : Color{165, 175, 190, 255});
            ly += 18;
        }
    }
}

void drawOverlays(const Session& session,
                  const PresentationSettings& settings,
                  TileCoord hoveredTile,
                  bool hasHoverTile) {
    const int ts = UiLayout::kTileSize;

    // Efeito visual de Rewind (onda ciano breve)
    if (settings.rewindFlashTimer > 0.0f) {
        const float t = settings.rewindFlashTimer / 0.45f;
        const unsigned char alpha = static_cast<unsigned char>(115.0f * t);
        DrawRectangle(0, 0, UiLayout::kMapWidthPx, UiLayout::kMapHeightPx, Color{80, 220, 255, alpha});
        const float radius = (1.0f - t) * 520.0f;
        DrawCircleLines(UiLayout::kMapWidthPx / 2, UiLayout::kMapHeightPx / 2, radius, Color{170, 245, 255, alpha});
    }

    // Métricas de diagnóstico (V0.2)
    if (settings.showMetrics) {
        char mbuf[128];
        const std::size_t histBytes = session.history().size() * sizeof(WorldState);
        std::snprintf(mbuf, sizeof(mbuf), "FPS: %d | Tick: %llu | Hist: %zu/%zu (%.1f KB)",
                      GetFPS(),
                      static_cast<unsigned long long>(session.world().tick),
                      session.history().size(),
                      session.history().capacity(),
                      static_cast<double>(histBytes) / 1024.0);
        drawPanel(14.0f, static_cast<float>(UiLayout::kMapHeightPx - 36), 430.0f, 26.0f,
                  Color{12, 16, 24, 225}, Color{90, 160, 210, 255});
        DrawText(mbuf, 24, UiLayout::kMapHeightPx - 29, 13, Color{140, 230, 255, 255});
    }

    // Sobreposição de pausa + cursor de objeto temporal
    if (session.screen() == ScreenState::Playing && session.timeMode() == TimeMode::Paused) {
        DrawRectangle(0, 0, UiLayout::kMapWidthPx, UiLayout::kMapHeightPx, Color{18, 28, 52, 50});
        drawPanel(14.0f, 10.0f, 700.0f, 32.0f, Color{16, 20, 30, 225}, YELLOW);
        const char* toolBanner = (settings.selectedTool == ItemType::StasisSeal)
                                     ? "PAUSADO [Tab: Selo Estase] - Clique no mapa para paralisar inimigos (-2 cr)"
                                     : "PAUSADO [Tab: Pocao +30HP] - Clique no mapa para colocar Pocao Temporal (-2 cr)";
        DrawText(toolBanner, 26, 18, 14, YELLOW);

        if (hasHoverTile) {
            const CommandResult check = session.canPlaceItemAt(hoveredTile, settings.selectedTool);
            const int px = hoveredTile.x * ts;
            const int py = hoveredTile.y * ts;
            const Color hl = check.success ? Color{70, 240, 140, 110} : Color{240, 65, 65, 110};
            const Color border = check.success ? GREEN : RED;
            DrawRectangle(px, py, ts, ts, hl);
            DrawRectangleLinesEx(Rectangle{static_cast<float>(px), static_cast<float>(py),
                                           static_cast<float>(ts), static_cast<float>(ts)},
                                 2.0f, border);
            if (check.success && settings.selectedTool == ItemType::StasisSeal) {
                DrawCircleLines(px + ts / 2, py + ts / 2,
                                Config::kStasisEffectRadiusTiles * static_cast<float>(ts),
                                Color{160, 140, 255, 180});
            }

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
        char titleSub[384];
        std::snprintf(titleSub, sizeof(titleSub),
                      "Modo [G]: %s | Mapa [< / >]: %d/3 - %s\nPersonalidade [Cima / Baixo]: %s\n[H] Ajuda e Creditos  |  [Enter] Iniciar Expedicao",
                      session.isCampaignMode() ? "Campanha (3 Atos)" : "Mapa Unico",
                      session.selectedLayout() + 1, session.selectedLayoutName().c_str(),
                      session.selectedPersonalityName().c_str());
        drawCenterModal("CHRONOS - Ecos do Tempo",
                        titleSub,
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

    // Modal de Ajuda / Sobre ([H])
    if (settings.showHelp) {
        DrawRectangle(0, 0, UiLayout::kMapWidthPx, UiLayout::kMapHeightPx, Color{6, 8, 14, 210});
        const int hw = 660;
        const int hh = 400;
        const int hx = (UiLayout::kMapWidthPx - hw) / 2;
        const int hy = (UiLayout::kMapHeightPx - hh) / 2;
        drawPanel(static_cast<float>(hx), static_cast<float>(hy),
                  static_cast<float>(hw), static_cast<float>(hh),
                  Color{18, 22, 32, 252}, Color{110, 225, 255, 255});
        DrawText("AJUDA E LICENCAS - CHRONOS V1.0", hx + 26, hy + 24, 22, Color{110, 225, 255, 255});
        DrawText(
            "Como jogar:\n"
            "- O heroi age sozinho (explora, luta, recua e descansa na Taverna/Santuario).\n"
            "- Voce controla o tempo gastando cristais finitos (10 iniciais, +4 por ato na Campanha).\n\n"
            "Atalhos:\n"
            "- [Espaco] Pausar (-1 cr) / Retomar (0)   |   [F] 2x (-1 cr) / 1x (0)\n"
            "- [R] Rewind ate 10s (-3 cr)              |   [Tab] Alternar Pocao / Selo de Estase\n"
            "- [Clique Esq] Colocar objeto em pausa    |   [M] Volume  [C] Contraste  [I] Metricas\n"
            "- [N] Nova expedicao                      |   [H] Fechar esta janela\n\n"
            "Creditos e Licencas:\n"
            "- Codigo e audio procedural originais de Chronos (C++17).\n"
            "- Biblioteca grafica: Raylib (licenca zlib/libpng).",
            hx + 26, hy + 68, 14, WHITE);
    }
}

} // namespace

void Renderer::draw(const Session& session,
                    const PresentationSettings& settings,
                    TileCoord hoveredTile,
                    bool hasHoverTile) {
    BeginDrawing();
    ClearBackground(Color{12, 14, 20, 255});

    drawMap(session, settings);
    drawEntities(session);
    drawOverlays(session, settings, hoveredTile, hasHoverTile);
    drawHud(session, settings);

    EndDrawing();
}

} // namespace chronos
