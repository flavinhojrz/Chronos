#pragma once

#include <cstdint>

namespace chronos {

struct Config {
    // Simulação e relógio
    static constexpr int kTicksPerSecond = 30;
    static constexpr double kFixedStepSeconds = 1.0 / static_cast<double>(kTicksPerSecond);
    static constexpr double kMaxFrameDeltaSeconds = 0.25;
    static constexpr int kMaxStepsPerFrame = 8;

    // Histórico temporal (30 Hz * 10 s + estado atual = 301)
    static constexpr std::size_t kHistoryCapacity = 301;
    static constexpr int kMinRewindTicks = 30;   // 1 s
    static constexpr int kMaxRewindTicks = 300;  // 10 s

    // Economia
    static constexpr int kInitialCrystals = 10;
    static constexpr int kMaxLoops = 3;
    static constexpr int kCostPause = 1;
    static constexpr int kCostRewind = 3;
    static constexpr int kCostFastForward = 1;
    static constexpr int kCostPlacePotion = 2;
    static constexpr int kCostPlaceStasisSeal = 2;

    // Mapa
    static constexpr int kMapWidth = 32;
    static constexpr int kMapHeight = 20;

    // Herói
    static constexpr int kHeroMaxHp = 100;
    static constexpr int kHeroAttackDamage = 15;
    static constexpr int kHeroAttackCooldownTicks = 24; // 0.8 s a 30 Hz
    static constexpr float kHeroAttackRangeTiles = 1.25f;
    static constexpr float kHeroSpeedTilesPerSec = 2.5f;
    static constexpr float kHeroAggroRangeTiles = 5.0f;
    static constexpr float kHeroPotionSeekRangeTiles = 4.5f;
    static constexpr int kHeroFleeHpThreshold = 30;
    static constexpr int kHeroResumeHpThreshold = 60;
    static constexpr int kHeroSanctuaryTargetHp = 90;
    static constexpr int kHeroUsePotionHpThreshold = 80;
    static constexpr int kSanctuaryHealPerSecond = 15; // 1 HP a cada 2 ticks
    static constexpr int kHeroStuckTimeoutTicks = 150; // 5 s sem progresso

    // Inimigos
    static constexpr int kSentinelMaxHp = 30;
    static constexpr int kSentinelAttackDamage = 8;
    static constexpr int kSentinelAttackCooldownTicks = 36; // 1.2 s
    static constexpr float kSentinelAttackRangeTiles = 1.2f;
    static constexpr float kSentinelAggroRangeTiles = 4.5f;
    static constexpr float kSentinelLeashRangeTiles = 7.0f;
    static constexpr float kSentinelSpeedTilesPerSec = 1.8f;

    static constexpr int kShadowWatcherMaxHp = 22;
    static constexpr int kShadowWatcherAttackDamage = 6;
    static constexpr int kShadowWatcherAttackCooldownTicks = 24; // 0.8 s
    static constexpr float kShadowWatcherAttackRangeTiles = 1.2f;
    static constexpr float kShadowWatcherAggroRangeTiles = 5.0f;
    static constexpr float kShadowWatcherLeashRangeTiles = 7.5f;
    static constexpr float kShadowWatcherSpeedTilesPerSec = 2.3f;

    static constexpr int kGuardianMaxHp = 90;
    static constexpr int kGuardianAttackDamage = 20;
    static constexpr int kGuardianAttackCooldownTicks = 45; // 1.5 s
    static constexpr float kGuardianAttackRangeTiles = 1.35f;
    static constexpr float kGuardianAggroRangeTiles = 5.5f;
    static constexpr float kGuardianLeashRangeTiles = 8.0f;
    static constexpr float kGuardianSpeedTilesPerSec = 1.6f;

    // Armadilhas (ciclo de 3s = 90 ticks: 45 inativa, 30 aviso (1s), 15 ativa (0.5s))
    static constexpr int kTrapCycleTicks = 90;
    static constexpr int kTrapInactiveTicks = 45;
    static constexpr int kTrapWarningTicks = 30;
    static constexpr int kTrapActiveTicks = 15;
    static constexpr int kTrapDamage = 35;

    // Itens
    static constexpr int kPotionHealAmount = 30;
    static constexpr float kPickupRadiusTiles = 0.6f;
    static constexpr float kStasisTriggerRadiusTiles = 1.25f;
    static constexpr float kStasisEffectRadiusTiles = 2.5f;
    static constexpr int kStasisDurationTicks = 120; // 4.0 s a 30 Hz
};

} // namespace chronos
