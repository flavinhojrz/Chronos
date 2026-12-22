#pragma once

#include "core/Config.hpp"
#include "entities/Types.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace chronos {

enum class HeroState {
    Exploring,
    Fighting,
    Resting,
    Fleeing,
    Dead
};

struct Hero {
    EntityId id = 1;
    Vec2 pos{};
    int hp = Config::kHeroMaxHp;
    int maxHp = Config::kHeroMaxHp;
    HeroState state = HeroState::Exploring;

    EntityId targetEnemyId = 0;
    EntityId targetItemId = 0;
    TileCoord goalTile{};
    std::vector<TileCoord> path;
    std::size_t pathIndex = 0;

    int attackCooldownTicks = 0;
    int stuckTicks = 0;
    Vec2 lastProgressPos{};
    int healAccumulatorTicks = 0;
    std::string intent = "Explorando";

    // Telemetria visual reversível (V0.2)
    Tick lastAttackTick = 0;
    Vec2 lastAttackTargetPos{};
    bool hasAttacked = false;

    Tick lastDamagedTick = 0;
    int lastDamageTaken = 0;
    bool hasTakenDamage = false;

    Tick lastHealedTick = 0;
    int lastHealAmount = 0;
    bool hasHealed = false;
};

} // namespace chronos
