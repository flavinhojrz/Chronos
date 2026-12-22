#pragma once

#include "core/WorldState.hpp"
#include "world/TileMap.hpp"

namespace chronos {

struct ScenarioData {
    TileMap map;
    WorldState initialWorld;
};

class Scenario {
public:
    static ScenarioData createDefaultExpedition();
    static ScenarioData createRescueFixture();
};

} // namespace chronos
