#include "TestAssert.hpp"

#include "core/Config.hpp"
#include "core/Session.hpp"
#include "world/Scenario.hpp"

#include <iostream>

using namespace chronos;

namespace {

void S01_PauseFreezesSimulation() {
    Session s;
    s.startExpedition();
    s.stepTicks(30);
    CHRONOS_ASSERT(s.togglePause().success);

    const WorldState snap = s.world();
    for (int i = 0; i < 60; ++i) {
        s.updateFrame(1.0 / 60.0);
    }

    CHRONOS_ASSERT(s.world().tick == snap.tick);
    CHRONOS_ASSERT(s.world().hero.hp == snap.hero.hp);
    CHRONOS_ASSERT(s.world().hero.pos == snap.hero.pos);
}

void S02_FastForwardDoublesSimulatedTicks() {
    Session sNorm;
    sNorm.startExpedition();
    for (int i = 0; i < 60; ++i) {
        sNorm.updateFrame(1.0 / 60.0); // 1 s de parede -> ~30 ticks
    }

    Session sFast;
    sFast.startExpedition();
    CHRONOS_ASSERT(sFast.toggleFastForward().success);
    for (int i = 0; i < 60; ++i) {
        sFast.updateFrame(1.0 / 60.0); // 1 s de parede em 2x -> ~60 ticks
    }

    CHRONOS_ASSERT(sNorm.world().tick == 30);
    CHRONOS_ASSERT(sFast.world().tick == 60);
}

void S03_FixedStepIndependentOfFrameRate() {
    Session s60;
    s60.startExpedition();
    for (int i = 0; i < 120; ++i) {
        s60.updateFrame(1.0 / 60.0); // 2 s
    }

    Session s30;
    s30.startExpedition();
    for (int i = 0; i < 60; ++i) {
        s30.updateFrame(1.0 / 30.0); // 2 s
    }

    CHRONOS_ASSERT(s60.world().tick == s30.world().tick);
    CHRONOS_ASSERT(s60.world().hero.hp == s30.world().hero.hp);
    CHRONOS_ASSERT(s60.world().hero.pos == s30.world().hero.pos);
}

void S04_SingleCommandPerActionNotHeld() {
    Session s;
    s.startExpedition();
    // Pausa uma vez (-1 cristal)
    CHRONOS_ASSERT(s.togglePause().success);
    CHRONOS_ASSERT(s.crystals() == 9);
    // Retoma (0 cristais)
    CHRONOS_ASSERT(s.togglePause().success);
    CHRONOS_ASSERT(s.crystals() == 9);
}

void H01_RingBuffer360TicksRange60To360() {
    Session s;
    s.startExpedition();
    s.stepTicks(360);

    CHRONOS_ASSERT(s.world().tick == 360);
    CHRONOS_ASSERT(s.history().size() == 301);
    CHRONOS_ASSERT(s.history().oldestTick() == 60);
    CHRONOS_ASSERT(s.history().newestTick() == 360);
}

void H02_RewindFrom360Restores60() {
    Session s;
    s.startExpedition();
    s.stepTicks(60);
    const WorldState tick60 = s.world();

    s.stepTicks(300);
    CHRONOS_ASSERT(s.world().tick == 360);

    CHRONOS_ASSERT(s.rewind().success);
    CHRONOS_ASSERT(s.world().tick == 60);
    CHRONOS_ASSERT(s.world().hero.hp == tick60.hero.hp);
    CHRONOS_ASSERT(s.world().hero.pos == tick60.hero.pos);
    CHRONOS_ASSERT(s.world().hero.state == tick60.hero.state);
}

void H03_RewindMinThresholdAndPartial() {
    Session s;
    s.startExpedition();
    s.stepTicks(15); // 0.5 s
    CHRONOS_ASSERT(!s.rewind().success);
    CHRONOS_ASSERT(s.crystals() == 10);
    CHRONOS_ASSERT(s.world().tick == 15);

    s.stepTicks(30); // total 45 ticks (1.5 s)
    CHRONOS_ASSERT(s.rewind().success);
    CHRONOS_ASSERT(s.world().tick == 0); // Parcial: volta ao mais antigo disponível (0)
    CHRONOS_ASSERT(s.crystals() == 7);
}

void H04_RestoreRevertsAllMutableFields() {
    Session s;
    s.startExpedition();
    s.stepTicks(90);
    const WorldState snap90 = s.world();

    s.stepTicks(240); // Combate, traps, cooldowns, posições avançam
    CHRONOS_ASSERT(s.world().tick == 330);
    CHRONOS_ASSERT(s.rewind().success); // Volta 300 ticks -> 30 (Wait: 330 - 300 = 30)
    CHRONOS_ASSERT(s.world().tick == 30);

    // Avança de volta para 90 sem intervenção e compara
    s.stepTicks(60);
    CHRONOS_ASSERT(s.world().tick == 90);
    CHRONOS_ASSERT(s.world().hero.hp == snap90.hero.hp);
    CHRONOS_ASSERT(s.world().hero.pos == snap90.hero.pos);
    CHRONOS_ASSERT(s.world().hero.attackCooldownTicks == snap90.hero.attackCooldownTicks);
    CHRONOS_ASSERT(s.world().nextEntityId == snap90.nextEntityId);
    CHRONOS_ASSERT(s.world().rngState == snap90.rngState);
    CHRONOS_ASSERT(s.world().traps.size() == snap90.traps.size());
    for (std::size_t i = 0; i < snap90.traps.size(); ++i) {
        CHRONOS_ASSERT(s.world().traps[i].cycleTick == snap90.traps[i].cycleTick);
        CHRONOS_ASSERT(s.world().traps[i].phase == snap90.traps[i].phase);
    }
}

void H05_DeterministicReplayAfterRewind() {
    Session s;
    s.startExpedition();
    s.stepTicks(350);
    const WorldState at350 = s.world();

    CHRONOS_ASSERT(s.rewind().success); // Volta para 50
    CHRONOS_ASSERT(s.world().tick == 50);

    s.stepTicks(300); // Re-simula até 350 sem mudanças
    CHRONOS_ASSERT(s.world().tick == 350);
    CHRONOS_ASSERT(s.world().hero.hp == at350.hero.hp);
    CHRONOS_ASSERT(s.world().hero.pos == at350.hero.pos);
    CHRONOS_ASSERT(s.world().enemies.size() == at350.enemies.size());
    for (std::size_t i = 0; i < at350.enemies.size(); ++i) {
        CHRONOS_ASSERT(s.world().enemies[i].hp == at350.enemies[i].hp);
        CHRONOS_ASSERT(s.world().enemies[i].alive == at350.enemies[i].alive);
    }
}

void H06_PlacePotionAt360AndRewindTo60RemovesPotion() {
    Session s;
    s.startExpedition();
    s.stepTicks(360);
    const std::size_t itemsBefore = s.world().items.size();

    CHRONOS_ASSERT(s.togglePause().success); // 10 -> 9
    const TileCoord tile = TileCoord{4, 4};
    CHRONOS_ASSERT(s.placePotion(tile).success); // 9 -> 7
    CHRONOS_ASSERT(s.world().items.size() == itemsBefore + 1);

    CHRONOS_ASSERT(s.rewind().success); // 7 -> 4, volta ao tick 60
    CHRONOS_ASSERT(s.world().tick == 60);
    CHRONOS_ASSERT(s.world().items.size() == itemsBefore);
    CHRONOS_ASSERT(s.crystals() == 4);
}

void H07_RewindNormalizesModeAndClearsAccumulator() {
    Session s;
    s.startExpedition();
    s.toggleFastForward(); // 2x
    s.stepTicks(90);
    s.updateFrame(0.01); // Acumula um pouco

    CHRONOS_ASSERT(s.rewind().success);
    CHRONOS_ASSERT(s.timeMode() == TimeMode::Normal);
    CHRONOS_ASSERT(s.screen() == ScreenState::Playing);
    CHRONOS_ASSERT_NEAR(s.accumulator(), 0.0, 1e-9);
}

void H08_RewindTruncatesFutureBranch() {
    Session s;
    s.startExpedition();
    s.stepTicks(360);
    CHRONOS_ASSERT(s.rewind().success); // 360 -> 60
    CHRONOS_ASSERT(s.history().newestTick() == 60);
    CHRONOS_ASSERT(s.history().oldestTick() == 60);

    // Rewind imediato deve ser rejeitado (sem 30 ticks anteriores)
    CHRONOS_ASSERT(!s.rewind().success);

    // Avança nova ramificação
    s.stepTicks(45);
    CHRONOS_ASSERT(s.history().newestTick() == 105);
    CHRONOS_ASSERT(s.rewind().success);
    CHRONOS_ASSERT(s.world().tick == 60);
}

} // namespace

int main() {
    int passed = 0;
    try {
        RUN_TEST(S01_PauseFreezesSimulation);
        RUN_TEST(S02_FastForwardDoublesSimulatedTicks);
        RUN_TEST(S03_FixedStepIndependentOfFrameRate);
        RUN_TEST(S04_SingleCommandPerActionNotHeld);
        RUN_TEST(H01_RingBuffer360TicksRange60To360);
        RUN_TEST(H02_RewindFrom360Restores60);
        RUN_TEST(H03_RewindMinThresholdAndPartial);
        RUN_TEST(H04_RestoreRevertsAllMutableFields);
        RUN_TEST(H05_DeterministicReplayAfterRewind);
        RUN_TEST(H06_PlacePotionAt360AndRewindTo60RemovesPotion);
        RUN_TEST(H07_RewindNormalizesModeAndClearsAccumulator);
        RUN_TEST(H08_RewindTruncatesFutureBranch);
    } catch (const std::exception& ex) {
        std::cerr << "[FAIL] " << ex.what() << "\n";
        return 1;
    }
    std::cout << "test_time: " << passed << " passed.\n";
    return 0;
}
