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
    world_ = initialWorld_;
    history_.reset(world_);
    crystals_ = Config::kInitialCrystals;
    currentLoop_ = 1;
    accumulatorSeconds_ = 0.0;
    screen_ = ScreenState::Playing;
    timeMode_ = TimeMode::Normal;
    return succeed("Expedição iniciada! Ciclo 1/3.");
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
    history_.truncateAfter(targetTick);
    accumulatorSeconds_ = 0.0;
    screen_ = ScreenState::Playing;
    timeMode_ = TimeMode::Normal;
    return succeed("Rewind executado (-3 cristais).");
}

CommandResult Session::canPlacePotionAt(TileCoord tile) const {
    if (screen_ != ScreenState::Playing) {
        return CommandResult{false, "Disponível apenas durante a partida."};
    }
    if (timeMode_ != TimeMode::Paused) {
        return CommandResult{false, "Só é possível colocar poção durante a pausa."};
    }
    if (crystals_ < Config::kCostPlacePotion) {
        return CommandResult{false, "Cristais insuficientes (custo: 2)."};
    }
    if (hasActiveTemporalPotion()) {
        return CommandResult{false, "Já existe uma poção temporal ativa."};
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
    return CommandResult{true, "Tile válido para poção temporal (-2 cristais)."};
}

CommandResult Session::placePotion(TileCoord tile) {
    const CommandResult check = canPlacePotionAt(tile);
    if (!check.success) {
        return fail(check.message);
    }

    crystals_ -= Config::kCostPlacePotion;
    Item potion;
    potion.id = world_.nextEntityId++;
    potion.type = ItemType::Potion;
    potion.origin = ItemOrigin::Temporal;
    potion.tile = tile;
    potion.pos = tileCenter(tile);
    potion.healAmount = Config::kPotionHealAmount;
    potion.consumed = false;
    world_.items.push_back(potion);

    history_.replaceCurrent(world_);
    return succeed("Poção temporal colocada (-2 cristais).");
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
    world_ = initialWorld_;
    history_.reset(world_);
    crystals_ = Config::kInitialCrystals;
    currentLoop_ = 1;
    accumulatorSeconds_ = 0.0;
    screen_ = ScreenState::Playing;
    timeMode_ = TimeMode::Normal;
    return succeed("Nova expedição iniciada.");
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
            screen_ = ScreenState::Victory;
            timeMode_ = TimeMode::Paused;
            accumulatorSeconds_ = 0.0;
            lastFeedback_ = "Guardião derrotado! Vitória da expedição!";
            lastFeedbackIsError_ = false;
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
            screen_ = ScreenState::Victory;
            timeMode_ = TimeMode::Paused;
            accumulatorSeconds_ = 0.0;
            break;
        }
    }
}

} // namespace chronos
