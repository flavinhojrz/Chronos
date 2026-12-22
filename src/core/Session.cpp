#include "core/Session.hpp"

#include "systems/Navigation.hpp"

#include <algorithm>

namespace chronos {

Session::Session() {
    loadScenario(Scenario::createDefaultExpedition());
}

Session::Session(ScenarioData scenario) {
    loadScenario(std::move(scenario));
}

void Session::loadScenario(ScenarioData scenario) {
    map_ = std::move(scenario.map);
    initialWorld_ = std::move(scenario.initialWorld);
    world_ = initialWorld_;
    history_.reset(world_);
    screen_ = ScreenState::Title;
    timeMode_ = TimeMode::Normal;
    crystals_ = Config::kInitialCrystals;
    currentLoop_ = 1;
    accumulatorSeconds_ = 0.0;
    lastFeedback_ = "Observe o herói e controle o fluxo temporal.";
    lastFeedbackIsError_ = false;
}

void Session::selectLayout(int layoutIndex) {
    const int clamped = (layoutIndex % Scenario::kLayoutCount + Scenario::kLayoutCount) % Scenario::kLayoutCount;
    selectedLayout_ = clamped;
    loadScenario(Scenario::createExpedition(selectedLayout_, selectedPersonality_));
}

std::string Session::selectedLayoutName() const {
    return Scenario::layoutName(selectedLayout_);
}

void Session::selectPersonality(HeroPersonality personality) {
    selectedPersonality_ = personality;
    loadScenario(Scenario::createExpedition(selectedLayout_, selectedPersonality_));
}

std::string Session::selectedPersonalityName() const {
    return personalityName(selectedPersonality_);
}

void Session::setCampaignMode(bool enabled) {
    campaignMode_ = enabled;
    campaignAct_ = 1;
    if (campaignMode_) {
        selectedLayout_ = 0;
    }
    loadScenario(Scenario::createExpedition(selectedLayout_, selectedPersonality_));
}

void Session::applyProfileBonuses(const ProfileData& profile) {
    bonusInitialCrystals_ = profile.unlockedBonusCrystal ? 1 : 0;
    extendedStasisUnlocked_ = profile.unlockedExtendedStasis;
}

CommandResult Session::fail(const std::string& msg) {
    lastFeedback_ = msg;
    lastFeedbackIsError_ = true;
    return CommandResult{false, msg};
}

CommandResult Session::succeed(const std::string& msg) {
    lastFeedback_ = msg;
    lastFeedbackIsError_ = false;
    return CommandResult{true, msg};
}

bool Session::hasActiveTemporalPotion() const {
    for (const Item& item : world_.items) {
        if (!item.consumed && item.origin == ItemOrigin::Temporal) {
            return true;
        }
    }
    return false;
}

CommandResult Session::startExpedition() {
    if (screen_ != ScreenState::Title) {
        return fail("Expedição já iniciada.");
    }
    if (campaignMode_) {
        campaignAct_ = 1;
        selectedLayout_ = 0;
        auto data = Scenario::createExpedition(0, selectedPersonality_);
        map_ = std::move(data.map);
        initialWorld_ = std::move(data.initialWorld);
    }
    world_ = initialWorld_;
    history_.reset(world_);
    crystals_ = Config::kInitialCrystals + bonusInitialCrystals_;
    usedStasisSealThisRun_ = false;
    currentLoop_ = 1;
    accumulatorSeconds_ = 0.0;
    screen_ = ScreenState::Playing;
    timeMode_ = TimeMode::Normal;
    return succeed(campaignMode_ ? "Campanha iniciada! Ato 1/3." : "Expedição iniciada! Ciclo 1/3.");
}

CommandResult Session::togglePause() {
    if (screen_ != ScreenState::Playing) {
        return fail("Pausa indisponível nesta tela.");
    }
    if (timeMode_ == TimeMode::Paused) {
        timeMode_ = TimeMode::Normal;
        accumulatorSeconds_ = 0.0;
        return succeed("Tempo retomado (gratuito).");
    }
    if (crystals_ < Config::kCostPause) {
        return fail("Cristais insuficientes para pausar.");
    }
    crystals_ -= Config::kCostPause;
    timeMode_ = TimeMode::Paused;
    accumulatorSeconds_ = 0.0;
    return succeed("Tempo pausado (-1 cristal).");
}

CommandResult Session::toggleFastForward() {
    if (screen_ != ScreenState::Playing) {
        return fail("Aceleração indisponível nesta tela.");
    }
    if (timeMode_ == TimeMode::Paused) {
        return fail("Retome o tempo antes de acelerar.");
    }
    if (timeMode_ == TimeMode::FastForward) {
        timeMode_ = TimeMode::Normal;
        return succeed("Velocidade normal (gratuito).");
    }
    if (crystals_ < Config::kCostFastForward) {
        return fail("Cristais insuficientes para acelerar 2x.");
    }
    crystals_ -= Config::kCostFastForward;
    timeMode_ = TimeMode::FastForward;
    return succeed("Aceleração 2x ativada (-1 cristal).");
}

CommandResult Session::rewind() {
    if (screen_ != ScreenState::Playing && screen_ != ScreenState::DeathDecision) {
        return fail("Rewind indisponível nesta tela.");
    }
    if (crystals_ < Config::kCostRewind) {
        return fail("Cristais insuficientes para rewind (custo: 3).");
    }
    if (!history_.canRewind()) {
        return fail("Histórico insuficiente (mínimo 1 s).");
    }

    const Tick targetTick = history_.rewindTargetTick();
    auto targetSnap = history_.snapshotAt(targetTick);
    if (!targetSnap.has_value()) {
        return fail("Snapshot alvo indisponível.");
    }
    if (Simulation::evaluateOutcome(*targetSnap) == Outcome::HeroDead) {
        return fail("Nenhum estado vivo elegível para rewind.");
    }

    crystals_ -= Config::kCostRewind;
    world_ = *targetSnap;
    pushWorldEvent(world_, "Rewind para tick " + std::to_string(targetTick));
    history_.truncateAfter(targetTick);
    accumulatorSeconds_ = 0.0;
    screen_ = ScreenState::Playing;
    timeMode_ = TimeMode::Normal;
    return succeed("Rewind executado (-3 cristais).");
}

CommandResult Session::canPlacePotionAt(TileCoord tile) const {
    return canPlaceItemAt(tile, ItemType::Potion);
}

CommandResult Session::placePotion(TileCoord tile) {
    return placeItem(tile, ItemType::Potion);
}

CommandResult Session::canPlaceItemAt(TileCoord tile, ItemType type) const {
    if (screen_ != ScreenState::Playing) {
        return CommandResult{false, "Disponível apenas durante a partida."};
    }
    if (timeMode_ != TimeMode::Paused) {
        return CommandResult{false, "Só é possível colocar objeto durante a pausa."};
    }
    const int cost = (type == ItemType::StasisSeal) ? Config::kCostPlaceStasisSeal : Config::kCostPlacePotion;
    if (crystals_ < cost) {
        return CommandResult{false, "Cristais insuficientes (custo: 2)."};
    }
    if (hasActiveTemporalPotion()) {
        return CommandResult{false, "Já existe um objeto temporal ativo."};
    }
    if (!map_.inBounds(tile) || !map_.isWalkable(tile)) {
        return CommandResult{false, "Tile inválido ou bloqueado."};
    }
    if (map_.at(tile) == TileType::TrapFloor) {
        return CommandResult{false, "Não é permitido colocar sobre armadilha."};
    }
    for (const Trap& trap : world_.traps) {
        if (trap.tile == tile) {
            return CommandResult{false, "Não é permitido colocar sobre armadilha."};
        }
    }
    if (worldToTile(world_.hero.pos) == tile) {
        return CommandResult{false, "Tile ocupado pelo herói."};
    }
    for (const Enemy& e : world_.enemies) {
        if (e.alive && worldToTile(e.pos) == tile) {
            return CommandResult{false, "Tile ocupado por inimigo."};
        }
    }
    for (const Item& item : world_.items) {
        if (!item.consumed && item.tile == tile) {
            return CommandResult{false, "Tile já possui um item."};
        }
    }
    const TileCoord heroTile = worldToTile(world_.hero.pos);
    if (!Navigation::hasPath(map_, heroTile, tile)) {
        return CommandResult{false, "Tile inacessível para o herói."};
    }
    return CommandResult{true, (type == ItemType::StasisSeal)
                                   ? "Tile válido para Selo de Estase (-2 cristais)."
                                   : "Tile válido para poção temporal (-2 cristais)."};
}

CommandResult Session::placeItem(TileCoord tile, ItemType type) {
    const CommandResult check = canPlaceItemAt(tile, type);
    if (!check.success) {
        return fail(check.message);
    }

    const int cost = (type == ItemType::StasisSeal) ? Config::kCostPlaceStasisSeal : Config::kCostPlacePotion;
    crystals_ -= cost;
    Item item;
    item.id = world_.nextEntityId++;
    item.type = type;
    item.origin = ItemOrigin::Temporal;
    item.tile = tile;
    item.pos = tileCenter(tile);
    item.healAmount = (type == ItemType::Potion)
                          ? Config::kPotionHealAmount
                          : (extendedStasisUnlocked_ ? Config::kStasisDurationTicks + 30 : Config::kStasisDurationTicks);
    item.consumed = false;
    world_.items.push_back(item);
    if (type == ItemType::StasisSeal) {
        usedStasisSealThisRun_ = true;
    }

    pushWorldEvent(world_, (type == ItemType::StasisSeal)
                               ? "Selo de Estase colocado"
                               : "Pocao Temporal colocada");
    history_.replaceCurrent(world_);
    return succeed((type == ItemType::StasisSeal)
                       ? "Selo de Estase colocado (-2 cristais)."
                       : "Poção temporal colocada (-2 cristais).");
}

CommandResult Session::acceptDeath() {
    if (screen_ != ScreenState::DeathDecision) {
        return fail("Não está na tela de decisão de morte.");
    }
    accumulatorSeconds_ = 0.0;
    if (currentLoop_ >= Config::kMaxLoops) {
        screen_ = ScreenState::Defeat;
        timeMode_ = TimeMode::Paused;
        return succeed("Terceiro ciclo encerrado. Derrota definitiva.");
    }

    currentLoop_++;
    world_ = initialWorld_;
    history_.reset(world_);
    screen_ = ScreenState::Playing;
    timeMode_ = TimeMode::Normal;
    return succeed("Novo ciclo iniciado.");
}

CommandResult Session::startNewRun() {
    if (campaignMode_) {
        campaignAct_ = 1;
        selectedLayout_ = 0;
        auto data = Scenario::createExpedition(0, selectedPersonality_);
        map_ = std::move(data.map);
        initialWorld_ = std::move(data.initialWorld);
    }
    world_ = initialWorld_;
    history_.reset(world_);
    crystals_ = Config::kInitialCrystals + bonusInitialCrystals_;
    usedStasisSealThisRun_ = false;
    currentLoop_ = 1;
    accumulatorSeconds_ = 0.0;
    screen_ = ScreenState::Playing;
    timeMode_ = TimeMode::Normal;
    return succeed(campaignMode_ ? "Nova campanha iniciada! Ato 1/3." : "Nova expedição iniciada.");
}

void Session::handleVictoryOutcome() {
    if (campaignMode_ && campaignAct_ < Scenario::kLayoutCount) {
        const int savedLevel = world_.hero.level;
        const int savedXp = world_.hero.xp;
        const int savedBonusDmg = world_.hero.bonusDamage;
        const int savedMaxHp = world_.hero.maxHp;

        campaignAct_++;
        selectedLayout_ = campaignAct_ - 1;
        auto nextData = Scenario::createExpedition(selectedLayout_, selectedPersonality_);
        map_ = std::move(nextData.map);
        initialWorld_ = std::move(nextData.initialWorld);
        initialWorld_.hero.level = savedLevel;
        initialWorld_.hero.xp = savedXp;
        initialWorld_.hero.bonusDamage = savedBonusDmg;
        initialWorld_.hero.maxHp = savedMaxHp;
        initialWorld_.hero.hp = savedMaxHp;

        world_ = initialWorld_;
        crystals_ += 4;
        currentLoop_ = 1;
        history_.reset(world_);
        accumulatorSeconds_ = 0.0;
        screen_ = ScreenState::Playing;
        timeMode_ = TimeMode::Normal;
        lastFeedback_ = "Ato " + std::to_string(campaignAct_) + "/3 iniciado! (+4 cristais)";
        lastFeedbackIsError_ = false;
        pushWorldEvent(world_, lastFeedback_);
        return;
    }

    screen_ = ScreenState::Victory;
    timeMode_ = TimeMode::Paused;
    accumulatorSeconds_ = 0.0;
    lastFeedback_ = campaignMode_
                        ? "Campanha concluida! Todos os 3 atos vencidos!"
                        : "Guardião derrotado! Vitória da expedição!";
    lastFeedbackIsError_ = false;
}

void Session::updateFrame(double frameDeltaSeconds) {
    if (screen_ != ScreenState::Playing || timeMode_ == TimeMode::Paused) {
        return;
    }

    double clamped = std::clamp(frameDeltaSeconds, 0.0, Config::kMaxFrameDeltaSeconds);
    if (timeMode_ == TimeMode::FastForward) {
        clamped *= 2.0;
    }
    accumulatorSeconds_ += clamped;

    int steps = 0;
    while (accumulatorSeconds_ >= Config::kFixedStepSeconds && steps < Config::kMaxStepsPerFrame) {
        accumulatorSeconds_ -= Config::kFixedStepSeconds;
        Simulation::step(world_, map_);
        history_.record(world_);
        steps++;

        const Outcome out = Simulation::evaluateOutcome(world_);
        if (out == Outcome::HeroDead) {
            screen_ = ScreenState::DeathDecision;
            timeMode_ = TimeMode::Paused;
            accumulatorSeconds_ = 0.0;
            lastFeedback_ = "O herói caiu! Use Rewind (R) ou aceite novo ciclo (Enter).";
            lastFeedbackIsError_ = true;
            return;
        }
        if (out == Outcome::Victory) {
            handleVictoryOutcome();
            return;
        }
    }

    // Descartar excesso documentado caso atinja teto de passos por frame
    if (steps >= Config::kMaxStepsPerFrame && accumulatorSeconds_ >= Config::kFixedStepSeconds) {
        accumulatorSeconds_ = 0.0;
    }
}

void Session::stepTicks(int ticks) {
    for (int i = 0; i < ticks; ++i) {
        if (screen_ != ScreenState::Playing || timeMode_ == TimeMode::Paused) {
            break;
        }
        Simulation::step(world_, map_);
        history_.record(world_);

        const Outcome out = Simulation::evaluateOutcome(world_);
        if (out == Outcome::HeroDead) {
            screen_ = ScreenState::DeathDecision;
            timeMode_ = TimeMode::Paused;
            accumulatorSeconds_ = 0.0;
            break;
        }
        if (out == Outcome::Victory) {
            handleVictoryOutcome();
            break;
        }
    }
}

} // namespace chronos
