#pragma once

#include "core/Config.hpp"
#include "core/Profile.hpp"
#include "core/Simulation.hpp"
#include "core/WorldState.hpp"
#include "systems/TimeHistory.hpp"
#include "world/Scenario.hpp"
#include "world/TileMap.hpp"

#include <string>

namespace chronos {

enum class ScreenState {
    Title,
    Playing,
    DeathDecision,
    Victory,
    Defeat
};

enum class TimeMode {
    Normal,
    Paused,
    FastForward
};

struct CommandResult {
    bool success = false;
    std::string message;
};

class Session {
public:
    Session();
    explicit Session(ScenarioData scenario);

    void loadScenario(ScenarioData scenario);
    void selectLayout(int layoutIndex);
    int selectedLayout() const { return selectedLayout_; }
    std::string selectedLayoutName() const;

    void selectPersonality(HeroPersonality personality);
    HeroPersonality selectedPersonality() const { return selectedPersonality_; }
    std::string selectedPersonalityName() const;

    void setCampaignMode(bool enabled);
    bool isCampaignMode() const { return campaignMode_; }
    int campaignAct() const { return campaignAct_; }
    void applyProfileBonuses(const ProfileData& profile);
    bool usedStasisSealThisRun() const { return usedStasisSealThisRun_; }

    CommandResult startExpedition();
    CommandResult togglePause();
    CommandResult toggleFastForward();
    CommandResult rewind();
    CommandResult canPlacePotionAt(TileCoord tile) const;
    CommandResult placePotion(TileCoord tile);
    CommandResult canPlaceItemAt(TileCoord tile, ItemType type) const;
    CommandResult placeItem(TileCoord tile, ItemType type);
    CommandResult acceptDeath();
    CommandResult startNewRun();

    // Avança a simulação usando passo fixo e acumulador.
    void updateFrame(double frameDeltaSeconds);

    // Avança exatamente N ticks em modo headless (útil para testes e QA determinístico).
    void stepTicks(int ticks);

    const TileMap& map() const { return map_; }
    const WorldState& world() const { return world_; }
    const TimeHistory& history() const { return history_; }

    ScreenState screen() const { return screen_; }
    TimeMode timeMode() const { return timeMode_; }
    int crystals() const { return crystals_; }
    int currentLoop() const { return currentLoop_; }
    double accumulator() const { return accumulatorSeconds_; }
    const std::string& lastFeedback() const { return lastFeedback_; }
    bool lastFeedbackIsError() const { return lastFeedbackIsError_; }

private:
    TileMap map_;
    WorldState initialWorld_;
    WorldState world_;
    TimeHistory history_;

    ScreenState screen_ = ScreenState::Title;
    TimeMode timeMode_ = TimeMode::Normal;
    int selectedLayout_ = 0;
    HeroPersonality selectedPersonality_ = HeroPersonality::Balanced;
    bool campaignMode_ = false;
    int campaignAct_ = 1;
    int crystals_ = Config::kInitialCrystals;
    int bonusInitialCrystals_ = 0;
    bool extendedStasisUnlocked_ = false;
    bool usedStasisSealThisRun_ = false;
    int currentLoop_ = 1;
    double accumulatorSeconds_ = 0.0;
    std::string lastFeedback_;
    bool lastFeedbackIsError_ = false;

    CommandResult fail(const std::string& msg);
    CommandResult succeed(const std::string& msg);
    bool hasActiveTemporalPotion() const;
    void handleVictoryOutcome();
};

} // namespace chronos
