#pragma once

#include "core/WorldState.hpp"
#include "world/TileMap.hpp"

namespace chronos {

class HeroAI {
public:
    static void update(WorldState& world, const TileMap& map);
};

} // namespace chronos
