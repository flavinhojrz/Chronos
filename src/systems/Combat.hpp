#pragma once

#include "core/WorldState.hpp"
#include "world/TileMap.hpp"

namespace chronos {

class Combat {
public:
    static void updateTraps(WorldState& world);
    static void resolveItems(WorldState& world);
    static void resolveAttacks(WorldState& world);
    static void resolveSanctuaryHeal(WorldState& world, const TileMap& map);
};

} // namespace chronos
