#pragma once

#include "core/WorldState.hpp"
#include "world/TileMap.hpp"

#include <string>

namespace chronos {

struct ScenarioData {
    TileMap map;
    WorldState initialWorld;
};

class Scenario {
public:
    static constexpr int kLayoutCount = 3;

    static std::string layoutName(int layoutIndex);
    static ScenarioData createExpedition(int layoutIndex, HeroPersonality personality = HeroPersonality::Balanced);
    static ScenarioData createDefaultExpedition();
    static ScenarioData createRescueFixture();
};

} // namespace chronos
