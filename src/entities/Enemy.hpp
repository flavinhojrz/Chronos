#pragma once

#include "entities/Types.hpp"

namespace chronos {

enum class EnemyType {
    Sentinel,
    ShadowWatcher,
    Guardian
};

struct Enemy {
    EntityId id = 0;
    EnemyType type = EnemyType::Sentinel;
    Vec2 pos{};
    Vec2 homePos{};
    int hp = 0;
    int maxHp = 0;
    int damage = 0;
    int attackCooldownTicks = 0;
    int attackIntervalTicks = 0;
    float attackRange = 1.2f;
    float aggroRange = 4.5f;
    float leashRange = 7.0f;
    float speed = 1.8f;
    bool alive = true;
    bool aggroed = false;
    int stunnedTicks = 0;

    // Telemetria visual reversível (V0.2)
    Tick lastAttackTick = 0;
    bool hasAttacked = false;
    Tick lastDamagedTick = 0;
    int lastDamageTaken = 0;
    bool hasTakenDamage = false;
};

} // namespace chronos
