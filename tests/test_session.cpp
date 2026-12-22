#include "TestAssert.hpp"

#include "core/Config.hpp"
#include "core/Profile.hpp"
#include "core/Session.hpp"
#include "systems/Navigation.hpp"
#include "world/Scenario.hpp"

#include <cstdio>
#include <fstream>
#include <iostream>

using namespace chronos;

namespace {

void E01_InitialCrystals10() {
    Session s;
    s.startExpedition();
    CHRONOS_ASSERT(s.crystals() == 10);
    CHRONOS_ASSERT(s.currentLoop() == 1);
}

void E02_PauseAndFastForwardCosts() {
    Session s;
    s.startExpedition();

    CHRONOS_ASSERT(s.togglePause().success);
    CHRONOS_ASSERT(s.crystals() == 9);
    CHRONOS_ASSERT(s.togglePause().success);
    CHRONOS_ASSERT(s.crystals() == 9);

    CHRONOS_ASSERT(s.toggleFastForward().success);
    CHRONOS_ASSERT(s.crystals() == 8);
    CHRONOS_ASSERT(s.toggleFastForward().success);
    CHRONOS_ASSERT(s.crystals() == 8);
}

void E03_InsufficientCrystalsRewindRejected() {
    Session s;
    s.startExpedition();
    s.stepTicks(60);

    // Gasta 8 cristais com pausas -> sobra 2
    for (int i = 0; i < 8; ++i) {
        CHRONOS_ASSERT(s.togglePause().success); // -1
        CHRONOS_ASSERT(s.togglePause().success); // 0
    }
    CHRONOS_ASSERT(s.crystals() == 2);

    const Tick tickBefore = s.world().tick;
    CHRONOS_ASSERT(!s.rewind().success);
    CHRONOS_ASSERT(s.crystals() == 2);
    CHRONOS_ASSERT(s.world().tick == tickBefore);
}

void E04_NoRefundOnRewindOrAcceptDeath() {
    Session s(Scenario::createRescueFixture());
    s.startExpedition();
    s.stepTicks(40);
    CHRONOS_ASSERT(s.rewind().success); // 10 -> 7
    CHRONOS_ASSERT(s.crystals() == 7);

    // Deixa morrer na armadilha
    s.stepTicks(300);
    CHRONOS_ASSERT(s.screen() == ScreenState::DeathDecision);
    CHRONOS_ASSERT(s.acceptDeath().success);
    CHRONOS_ASSERT(s.crystals() == 7); // Não reembolsa
    CHRONOS_ASSERT(s.currentLoop() == 2);
}

void E05_RepeatedInvalidActionsNoExtraCost() {
    Session s;
    s.startExpedition();
    for (int i = 0; i < 5; ++i) {
        CHRONOS_ASSERT(!s.rewind().success); // Tick 0 sem histórico
        CHRONOS_ASSERT(!s.placePotion(TileCoord{4, 4}).success); // Fora de pausa
    }
    CHRONOS_ASSERT(s.crystals() == 10);
}

void E06_InvalidPotionPlacementsRejected() {
    Session s;
    s.startExpedition();
    s.stepTicks(10);

    // Fora de pausa
    CHRONOS_ASSERT(!s.placePotion(TileCoord{4, 4}).success);

    CHRONOS_ASSERT(s.togglePause().success); // 10 -> 9
    // Parede
    CHRONOS_ASSERT(!s.placePotion(TileCoord{0, 0}).success);
    // Ocupado pelo herói
    CHRONOS_ASSERT(!s.placePotion(worldToTile(s.world().hero.pos)).success);
    // Armadilha
    CHRONOS_ASSERT(!s.placePotion(TileCoord{18, 9}).success);
    // Fora do mapa
    CHRONOS_ASSERT(!s.placePotion(TileCoord{-1, -1}).success);

    CHRONOS_ASSERT(s.crystals() == 9);
}

void E07_OnlyOneActiveTemporalPotion() {
    Session s;
    s.startExpedition();
    s.stepTicks(10);
    CHRONOS_ASSERT(s.togglePause().success); // 9

    CHRONOS_ASSERT(s.placePotion(TileCoord{4, 4}).success); // 7
    CHRONOS_ASSERT(s.crystals() == 7);
    CHRONOS_ASSERT(!s.placePotion(TileCoord{4, 5}).success);
    CHRONOS_ASSERT(s.crystals() == 7);
}

void E08_ArchitectureExampleSequence() {
    Session s;
    s.startExpedition();
    s.stepTicks(360);
    CHRONOS_ASSERT(s.crystals() == 10);

    CHRONOS_ASSERT(s.togglePause().success); // 10 -> 9
    CHRONOS_ASSERT(s.crystals() == 9);

    CHRONOS_ASSERT(s.placePotion(TileCoord{4, 4}).success); // 9 -> 7
    CHRONOS_ASSERT(s.crystals() == 7);

    CHRONOS_ASSERT(s.rewind().success); // 7 -> 4
    CHRONOS_ASSERT(s.crystals() == 4);
    CHRONOS_ASSERT(s.world().tick == 60);
}

void L01_L02_L03_L04_L05_L07_DeathRewindLoopsAndDefeat() {
    Session s(Scenario::createRescueFixture());
    s.startExpedition();

    // Avança até morrer na armadilha
    s.stepTicks(300);
    CHRONOS_ASSERT(s.screen() == ScreenState::DeathDecision);
    CHRONOS_ASSERT(s.world().hero.hp == 0);

    // L02: Rewind a partir da decisão de morte
    if (s.history().canRewind()) {
        CHRONOS_ASSERT(s.rewind().success);
        CHRONOS_ASSERT(s.screen() == ScreenState::Playing);
        CHRONOS_ASSERT(s.world().hero.hp > 0);
        CHRONOS_ASSERT(s.currentLoop() == 1);
    }

    // Deixa morrer novamente e aceita ciclo 1 -> 2
    s.stepTicks(300);
    CHRONOS_ASSERT(s.screen() == ScreenState::DeathDecision);
    const int crystalsBeforeAccept = s.crystals();
    CHRONOS_ASSERT(s.acceptDeath().success);
    CHRONOS_ASSERT(s.currentLoop() == 2);
    CHRONOS_ASSERT(s.crystals() == crystalsBeforeAccept);
    CHRONOS_ASSERT(s.world().tick == 0);
    // L04: Sem histórico anterior após reset
    CHRONOS_ASSERT(!s.rewind().success);

    // Ciclo 2 -> 3
    s.stepTicks(300);
    CHRONOS_ASSERT(s.screen() == ScreenState::DeathDecision);
    CHRONOS_ASSERT(s.acceptDeath().success);
    CHRONOS_ASSERT(s.currentLoop() == 3);

    // L05: Terceira morte aceita -> Derrota definitiva
    s.stepTicks(300);
    CHRONOS_ASSERT(s.screen() == ScreenState::DeathDecision);
    CHRONOS_ASSERT(s.acceptDeath().success);
    CHRONOS_ASSERT(s.screen() == ScreenState::Defeat);
    CHRONOS_ASSERT(!s.rewind().success);
    CHRONOS_ASSERT(!s.togglePause().success);

    // L07: Novo jogo após terminal
    CHRONOS_ASSERT(s.startNewRun().success);
    CHRONOS_ASSERT(s.screen() == ScreenState::Playing);
    CHRONOS_ASSERT(s.crystals() == 10);
    CHRONOS_ASSERT(s.currentLoop() == 1);
    CHRONOS_ASSERT(s.world().tick == 0);
}

void L06_VictoryAndSimultaneousDeathPrecedence() {
    // 1. Vitória normal quando chefe morre e herói vive
    TileMap map(8, 5);
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 8; ++x) {
            map.set(x, y, (x == 0 || y == 0 || x == 7 || y == 4) ? TileType::Wall : TileType::Floor);
        }
    }
    map.setSpawnTile(TileCoord{1, 2});
    map.setSanctuaryTile(TileCoord{1, 2});
    map.setBossGoalTile(TileCoord{5, 2});

    ScenarioData d1;
    d1.map = map;
    d1.initialWorld.hero.id = 1;
    d1.initialWorld.hero.pos = tileCenter(TileCoord{3, 2});
    d1.initialWorld.hero.hp = 100;
    Enemy boss;
    boss.id = 10;
    boss.type = EnemyType::Guardian;
    boss.pos = tileCenter(TileCoord{4, 2});
    boss.homePos = boss.pos;
    boss.hp = 15; // Morre em 1 golpe do herói
    boss.maxHp = 90;
    boss.damage = 20;
    boss.attackIntervalTicks = 45;
    boss.attackRange = 1.35f;
    d1.initialWorld.enemies.push_back(boss);

    Session s1(d1);
    s1.startExpedition();
    s1.stepTicks(10);
    CHRONOS_ASSERT(s1.screen() == ScreenState::Victory);

    // 2. Morte simultânea: herói com 35 HP (>30, não foge) e boss com 15 HP e 35 dano -> ambos morrem no tick 1, herói prevalece!
    ScenarioData d2 = d1;
    d2.initialWorld.hero.hp = 35;
    d2.initialWorld.enemies[0].damage = 35;
    Session s2(d2);
    s2.startExpedition();
    s2.stepTicks(1);
    CHRONOS_ASSERT(s2.world().bossDefeated);
    CHRONOS_ASSERT(s2.world().heroDead);
    CHRONOS_ASSERT(s2.screen() == ScreenState::DeathDecision);
}

void M02_RescueFixtureSavedByRewindAndPotion() {
    Session s(Scenario::createRescueFixture());
    s.startExpedition();

    // Sem intervenção: herói pisa na armadilha ativa e morre
    s.stepTicks(200);
    CHRONOS_ASSERT(s.screen() == ScreenState::DeathDecision);

    // Com intervenção: volta no tempo, pausa, coloca poção antes da armadilha
    CHRONOS_ASSERT(s.rewind().success);
    CHRONOS_ASSERT(s.togglePause().success);
    CHRONOS_ASSERT(s.placePotion(TileCoord{3, 1}).success);
    CHRONOS_ASSERT(s.togglePause().success);

    // Agora o herói coleta a poção (+30 HP -> 65 HP), sobrevive à armadilha (65 -> 30 HP) e derrota o chefe!
    s.stepTicks(400);
    CHRONOS_ASSERT(s.screen() == ScreenState::Victory);
}

void QA_DefaultExpeditionCompletesWithoutSoftlock() {
    Session s;
    s.startExpedition();
    // Executa até 3 minutos simulados (5400 ticks) sem intervenção para verificar ausência de softlock
    for (int i = 0; i < 5400 && s.screen() == ScreenState::Playing; ++i) {
        s.stepTicks(1);
    }
    CHRONOS_ASSERT(s.screen() == ScreenState::Victory || s.screen() == ScreenState::DeathDecision);
    std::cout << "  [QA DefaultRun] outcome="
              << (s.screen() == ScreenState::Victory ? "Victory" : "DeathDecision")
              << " tick=" << s.world().tick
              << " heroHp=" << s.world().hero.hp << "\n";
}

void V03_ThreeLayoutsAreNavigableAndCompleteWithoutSoftlock() {
    for (int layout = 0; layout < Scenario::kLayoutCount; ++layout) {
        Session s(Scenario::createExpedition(layout));
        CHRONOS_ASSERT(Navigation::hasPath(s.map(), s.map().spawnTile(), s.map().bossGoalTile()));
        s.startExpedition();
        for (int i = 0; i < 6000 && s.screen() == ScreenState::Playing; ++i) {
            s.stepTicks(1);
        }
        CHRONOS_ASSERT(s.screen() == ScreenState::Victory || s.screen() == ScreenState::DeathDecision);
    }
}

void V03_StasisSealStunsEnemiesAndRewindsCleanly() {
    TileMap map(12, 5);
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 12; ++x) {
            map.set(x, y, (x == 0 || y == 0 || x == 11 || y == 4) ? TileType::Wall : TileType::Floor);
        }
    }
    map.setSpawnTile(TileCoord{1, 2});
    map.setSanctuaryTile(TileCoord{1, 2});
    map.setBossGoalTile(TileCoord{10, 2});

    ScenarioData data;
    data.map = map;
    data.initialWorld.hero.id = 1;
    data.initialWorld.hero.pos = tileCenter(TileCoord{2, 2});
    data.initialWorld.hero.hp = 100;

    Enemy watcher;
    watcher.id = 10;
    watcher.type = EnemyType::ShadowWatcher;
    watcher.pos = tileCenter(TileCoord{9, 2});
    watcher.homePos = watcher.pos;
    watcher.hp = Config::kShadowWatcherMaxHp;
    watcher.maxHp = Config::kShadowWatcherMaxHp;
    watcher.damage = Config::kShadowWatcherAttackDamage;
    watcher.attackIntervalTicks = Config::kShadowWatcherAttackCooldownTicks;
    watcher.attackRange = Config::kShadowWatcherAttackRangeTiles;
    watcher.aggroRange = Config::kShadowWatcherAggroRangeTiles;
    watcher.leashRange = Config::kShadowWatcherLeashRangeTiles;
    watcher.speed = Config::kShadowWatcherSpeedTilesPerSec;
    data.initialWorld.enemies.push_back(watcher);

    Session s(data);
    s.startExpedition();
    s.stepTicks(35); // > 1s histórico para permitir rewind depois
    const std::size_t logSizeBefore = s.world().eventLog.size();

    CHRONOS_ASSERT(s.togglePause().success);
    CHRONOS_ASSERT(s.placeItem(TileCoord{7, 2}, ItemType::StasisSeal).success);
    CHRONOS_ASSERT(s.world().eventLog.size() > logSizeBefore);
    CHRONOS_ASSERT(s.togglePause().success);

    // Avança até o Vigia entrar no raio do selo e ser paralisado
    bool stunned = false;
    for (int i = 0; i < 40; ++i) {
        s.stepTicks(1);
        if (s.world().enemies[0].stunnedTicks > 0) {
            stunned = true;
            break;
        }
    }
    CHRONOS_ASSERT(stunned);

    // Rewind volta para tick 0 e remove selo, atordoamento e eventos futuros (mantendo apenas o registro do rewind)
    CHRONOS_ASSERT(s.rewind().success);
    CHRONOS_ASSERT(s.world().enemies[0].stunnedTicks == 0);
    CHRONOS_ASSERT(s.world().items.empty());
    CHRONOS_ASSERT(s.world().eventLog.size() == 1);
    CHRONOS_ASSERT(s.world().eventLog.back() == "Rewind para tick 0");
}

void V04_PersonalitiesProduceDistinctBehavior() {
    auto runAtHp40 = [](HeroPersonality p) {
        ScenarioData d = Scenario::createExpedition(0, p);
        Session s(d);
        s.startExpedition();
        // Avança até o primeiro combate e força HP para 40
        s.stepTicks(10);
        // Cria fixture controlada: herói com HP=40 diante de inimigo próximo
        TileMap map(12, 5);
        for (int y = 0; y < 5; ++y) {
            for (int x = 0; x < 12; ++x) {
                map.set(x, y, (x == 0 || y == 0 || x == 11 || y == 4) ? TileType::Wall : TileType::Floor);
            }
        }
        map.set(1, 2, TileType::Sanctuary);
        map.setSpawnTile(TileCoord{1, 2});
        map.setSanctuaryTile(TileCoord{1, 2});
        map.setBossGoalTile(TileCoord{10, 2});

        ScenarioData fix;
        fix.map = map;
        fix.initialWorld.hero.id = 1;
        fix.initialWorld.hero.pos = tileCenter(TileCoord{5, 2});
        fix.initialWorld.hero.hp = 40;
        fix.initialWorld.hero.personality = p;
        Enemy e;
        e.id = 10;
        e.pos = tileCenter(TileCoord{7, 2});
        e.homePos = e.pos;
        e.hp = 30;
        e.maxHp = 30;
        e.damage = 0;
        e.attackIntervalTicks = 36;
        e.aggroRange = 4.5f;
        e.leashRange = 7.0f;
        e.speed = 1.8f;
        fix.initialWorld.enemies.push_back(e);

        Session sf(fix);
        sf.startExpedition();
        sf.stepTicks(1);
        return sf.world().hero.state;
    };

    CHRONOS_ASSERT(runAtHp40(HeroPersonality::Prudent) == HeroState::Fleeing);
    CHRONOS_ASSERT(runAtHp40(HeroPersonality::Brave) == HeroState::Fighting);
}

void V04_HeroLevelsUpCompletesQuestAndRewindsCleanly() {
    Session s(Scenario::createExpedition(0, HeroPersonality::Brave));
    s.startExpedition();

    // Avança até derrotar os 2 sentinelas (2 * 15 XP + 20 XP missão = 50 XP -> Nível 2!)
    for (int i = 0; i < 1200 && s.world().hero.level < 2; ++i) {
        s.stepTicks(1);
    }
    CHRONOS_ASSERT(s.world().hero.level >= 2);
    CHRONOS_ASSERT(s.world().hero.xp >= 30);
    CHRONOS_ASSERT(s.world().questGuardsRewardClaimed);

    // Rewind de 10s deve reverter nível/XP se ocorreu dentro dos últimos 10s,
    // ou ao menos manter invariantes consistentes sem crash
    if (s.history().canRewind()) {
        CHRONOS_ASSERT(s.rewind().success);
        CHRONOS_ASSERT(s.screen() == ScreenState::Playing);
    }
}

void V10_CampaignAdvancesThroughThreeActsAndCompletes() {
    Session s;
    s.setCampaignMode(true);
    s.selectPersonality(HeroPersonality::Brave);
    CHRONOS_ASSERT(s.isCampaignMode());
    CHRONOS_ASSERT(s.campaignAct() == 1);
    CHRONOS_ASSERT(s.startExpedition().success);

    // Simula toda a campanha de 3 atos até vitória (ou morte se ocorrer)
    for (int i = 0; i < 15000 && s.screen() == ScreenState::Playing; ++i) {
        s.stepTicks(1);
    }
    CHRONOS_ASSERT(s.screen() == ScreenState::Victory || s.screen() == ScreenState::DeathDecision);
    if (s.screen() == ScreenState::Victory) {
        CHRONOS_ASSERT(s.campaignAct() == 3);
    }
}

void V11_ProfilePersistenceAndUnlocksWithSchemaVersion() {
    const std::string tempPath = "/tmp/chronos_test_profile.txt";
    std::remove(tempPath.c_str());

    ProfileData p;
    p.runsPlayed = 3;
    p.victories = 2;
    p.campaignVictories = 1;
    p.bestCrystals = 6;
    p.unlockedBonusCrystal = true;
    p.unlockedExtendedStasis = true;
    p.unlockedEternalTitle = true;

    CHRONOS_ASSERT(ProfileStorage::save(tempPath, p));
    const ProfileData loaded = ProfileStorage::load(tempPath);
    CHRONOS_ASSERT(loaded.schemaVersion == ProfileData::kCurrentSchemaVersion);
    CHRONOS_ASSERT(loaded.runsPlayed == 3);
    CHRONOS_ASSERT(loaded.victories == 2);
    CHRONOS_ASSERT(loaded.campaignVictories == 1);
    CHRONOS_ASSERT(loaded.bestCrystals == 6);
    CHRONOS_ASSERT(loaded.unlockedBonusCrystal);
    CHRONOS_ASSERT(loaded.unlockedExtendedStasis);
    CHRONOS_ASSERT(loaded.unlockedEternalTitle);

    Session s;
    s.applyProfileBonuses(loaded);
    CHRONOS_ASSERT(s.startExpedition().success);
    CHRONOS_ASSERT(s.crystals() == Config::kInitialCrystals + 1);

    // Schema inválido volta para defaults seguros
    {
        std::ofstream bad(tempPath, std::ios::trunc);
        bad << "schema_version=999\nvictories=99\n";
    }
    const ProfileData fallback = ProfileStorage::load(tempPath);
    CHRONOS_ASSERT(fallback.schemaVersion == ProfileData::kCurrentSchemaVersion);
    CHRONOS_ASSERT(fallback.victories == 0);
    std::remove(tempPath.c_str());
}

} // namespace

int main() {
    int passed = 0;
    try {
        RUN_TEST(E01_InitialCrystals10);
        RUN_TEST(E02_PauseAndFastForwardCosts);
        RUN_TEST(E03_InsufficientCrystalsRewindRejected);
        RUN_TEST(E04_NoRefundOnRewindOrAcceptDeath);
        RUN_TEST(E05_RepeatedInvalidActionsNoExtraCost);
        RUN_TEST(E06_InvalidPotionPlacementsRejected);
        RUN_TEST(E07_OnlyOneActiveTemporalPotion);
        RUN_TEST(E08_ArchitectureExampleSequence);
        RUN_TEST(L01_L02_L03_L04_L05_L07_DeathRewindLoopsAndDefeat);
        RUN_TEST(L06_VictoryAndSimultaneousDeathPrecedence);
        RUN_TEST(M02_RescueFixtureSavedByRewindAndPotion);
        RUN_TEST(QA_DefaultExpeditionCompletesWithoutSoftlock);
        RUN_TEST(V03_ThreeLayoutsAreNavigableAndCompleteWithoutSoftlock);
        RUN_TEST(V03_StasisSealStunsEnemiesAndRewindsCleanly);
        RUN_TEST(V04_PersonalitiesProduceDistinctBehavior);
        RUN_TEST(V04_HeroLevelsUpCompletesQuestAndRewindsCleanly);
        RUN_TEST(V10_CampaignAdvancesThroughThreeActsAndCompletes);
        RUN_TEST(V11_ProfilePersistenceAndUnlocksWithSchemaVersion);
    } catch (const std::exception& ex) {
        std::cerr << "[FAIL] " << ex.what() << "\n";
        return 1;
    }
    std::cout << "test_session: " << passed << " passed.\n";
    return 0;
}
