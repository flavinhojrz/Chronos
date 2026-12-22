#pragma once

#include "entities/Enemy.hpp"
#include "entities/Hero.hpp"
#include "entities/Item.hpp"
#include "entities/Trap.hpp"
#include "entities/Types.hpp"

#include <cstdint>
#include <string>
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
    int questGuardsTotal = 0;
    int questGuardsDefeated = 0;
    bool questGuardsRewardClaimed = false;
    std::vector<std::string> eventLog;
};

inline void pushWorldEvent(WorldState& world, const std::string& entry) {
    constexpr std::size_t kMaxEvents = 8;
    world.eventLog.push_back(entry);
    if (world.eventLog.size() > kMaxEvents) {
        world.eventLog.erase(world.eventLog.begin());
    }
}

} // namespace chronos
