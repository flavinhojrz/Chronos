#include "presentation/Game.hpp"

#include "presentation/Renderer.hpp"

#include "raylib.h"

#include <algorithm>
#include <cstdio>

namespace chronos {

void Game::run() {
    profile_ = ProfileStorage::load(ProfileStorage::defaultProfilePath());
    session_.applyProfileBonuses(profile_);

    InitWindow(UiLayout::kWindowWidth, UiLayout::kWindowHeight, "Chronos — Ecos do Tempo (V1.1)");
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
                profile_.runsPlayed++;
                profile_.victories++;
                profile_.bestCrystals = std::max(profile_.bestCrystals, session_.crystals());
                profile_.unlockedBonusCrystal = true;
                if (session_.usedStasisSealThisRun()) {
                    profile_.unlockedExtendedStasis = true;
                }
                if (session_.isCampaignMode()) {
                    profile_.campaignVictories++;
                    profile_.unlockedEternalTitle = true;
                }
                ProfileStorage::save(ProfileStorage::defaultProfilePath(), profile_);
                session_.applyProfileBonuses(profile_);

                char logBuf[160];
                std::snprintf(logBuf, sizeof(logBuf),
                              "VICTORY mode=%s layout=%d pers=%s crystals=%d loops=%d tick=%llu",
                              session_.isCampaignMode() ? "campaign" : "single",
                              session_.selectedLayout() + 1,
                              session_.selectedPersonalityName().c_str(),
                              session_.crystals(),
                              session_.currentLoop(),
                              static_cast<unsigned long long>(session_.world().tick));
                ProfileStorage::appendSessionLog(ProfileStorage::defaultSessionLogPath(), logBuf);
            } else if (prevScreen == ScreenState::DeathDecision) {
                audio_.playDefeat();
            } else if (prevScreen == ScreenState::Defeat) {
                audio_.playDefeat();
                profile_.runsPlayed++;
                ProfileStorage::save(ProfileStorage::defaultProfilePath(), profile_);

                char logBuf[160];
                std::snprintf(logBuf, sizeof(logBuf),
                              "DEFEAT mode=%s layout=%d pers=%s crystals=%d loops=%d tick=%llu",
                              session_.isCampaignMode() ? "campaign" : "single",
                              session_.selectedLayout() + 1,
                              session_.selectedPersonalityName().c_str(),
                              session_.crystals(),
                              session_.currentLoop(),
                              static_cast<unsigned long long>(session_.world().tick));
                ProfileStorage::appendSessionLog(ProfileStorage::defaultSessionLogPath(), logBuf);
            }
        }

        Renderer::draw(session_, settings_, hoveredTile, hasHoverTile);
    }

    audio_.shutdown();
    CloseWindow();
}

} // namespace chronos
