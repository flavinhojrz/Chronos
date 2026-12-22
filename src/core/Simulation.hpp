#pragma once

#include "core/WorldState.hpp"
#include "world/TileMap.hpp"

namespace chronos {

enum class Outcome {
    Ongoing,
    Victory,
    HeroDead
};

class Simulation {
public:
    // Executa exatamente 1 tick determinístico da simulação.
    static void step(WorldState& world, const TileMap& map);

    // Avalia desfecho respeitando precedência (morte do herói prevalece sobre vitória no mesmo tick).
    static Outcome evaluateOutcome(const WorldState& world);
};

} // namespace chronos
