#pragma once

#include "core/Config.hpp"
#include "entities/Types.hpp"

#include <vector>

namespace chronos {

enum class TrapPhase {
    Inactive,
    Warning,
    Active
};

struct Trap {
    EntityId id = 0;
    TileCoord tile{};
    TrapPhase phase = TrapPhase::Inactive;
    int cycleTick = 0; // 0 .. kTrapCycleTicks - 1
    int damage = Config::kTrapDamage;
    std::vector<EntityId> hitInCurrentPulse;
};

} // namespace chronos
