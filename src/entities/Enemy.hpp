#pragma once

#include "entities/Types.hpp"

namespace chronos {

enum class EnemyType {
    Sentinel,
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
};

} // namespace chronos
