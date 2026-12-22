#include "presentation/Game.hpp"

#include "presentation/Renderer.hpp"

#include "raylib.h"

#include <algorithm>

namespace chronos {

void Game::run() {
    InitWindow(UiLayout::kWindowWidth, UiLayout::kWindowHeight, "Chronos — Ecos do Tempo (V0.2)");
    SetTargetFPS(60);
    audio_.init();
    audio_.setVolumeLevel(settings_.volumeLevel);

    Tick prevHeroAttackTick = 0;
    Tick prevHeroDamageTick = 0;
    Tick prevHeroHealTick = 0;
    ScreenState prevScreen = session_.screen();

    while (!WindowShouldClose()) {
        const float frameDt = GetFrameTime();
        TileCoord hoveredTile{};
        bool hasHoverTile = false;

        const InputEvents events = Input::process(session_, settings_, hoveredTile, hasHoverTile);
        audio_.updateMusic();
        if (events.volumeChanged) {
            audio_.setVolumeLevel(settings_.volumeLevel);
        }
        if (events.pauseToggled) {
            audio_.playPause();
        }
        if (events.rewindTriggered) {
            audio_.playRewind();
            settings_.rewindFlashTimer = 0.45f;
            // Sincronizar marcadores de som para não disparar SFX antigos após rewind
            prevHeroAttackTick = session_.world().hero.lastAttackTick;
            prevHeroDamageTick = session_.world().hero.lastDamagedTick;
            prevHeroHealTick = session_.world().hero.lastHealedTick;
        }

        if (settings_.rewindFlashTimer > 0.0f) {
            settings_.rewindFlashTimer = std::max(0.0f, settings_.rewindFlashTimer - frameDt);
        }

        session_.updateFrame(static_cast<double>(frameDt));

        // Disparar SFX por novos eventos de simulação
        const WorldState& ws = session_.world();
        if (ws.hero.hasAttacked && ws.hero.lastAttackTick != prevHeroAttackTick) {
            prevHeroAttackTick = ws.hero.lastAttackTick;
            audio_.playAttack();
        }
        if (ws.hero.hasTakenDamage && ws.hero.lastDamagedTick != prevHeroDamageTick) {
            prevHeroDamageTick = ws.hero.lastDamagedTick;
            audio_.playHit();
        }
        if (ws.hero.hasHealed && ws.hero.lastHealedTick != prevHeroHealTick) {
            prevHeroHealTick = ws.hero.lastHealedTick;
            audio_.playHeal();
        }

        if (session_.screen() != prevScreen) {
            prevScreen = session_.screen();
            if (prevScreen == ScreenState::Victory) {
                audio_.playVictory();
            } else if (prevScreen == ScreenState::DeathDecision || prevScreen == ScreenState::Defeat) {
                audio_.playDefeat();
            }
        }

        Renderer::draw(session_, settings_, hoveredTile, hasHoverTile);
    }

    audio_.shutdown();
    CloseWindow();
}

} // namespace chronos
