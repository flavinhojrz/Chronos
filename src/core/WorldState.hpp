#pragma once

#include "entities/Enemy.hpp"
#include "entities/Hero.hpp"
#include "entities/Item.hpp"
#include "entities/Trap.hpp"
#include "entities/Types.hpp"

#include <cstdint>
#include <vector>

namespace chronos {

struct WorldState {
    Tick tick = 0;
    Hero hero;
    std::vector<Enemy> enemies;
    std::vector<Trap> traps;
    std::vector<Item> items;
    EntityId nextEntityId = 100;
    std::uint64_t rngState = 0x9E3779B97F4A7C15ULL;
    bool bossDefeated = false;
    bool heroDead = false;
};

} // namespace chronos
