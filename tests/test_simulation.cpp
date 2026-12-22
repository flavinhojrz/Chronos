#include "TestAssert.hpp"

#include "core/Config.hpp"
#include "core/Simulation.hpp"
#include "systems/Combat.hpp"
#include "systems/HeroAI.hpp"
#include "systems/Navigation.hpp"
#include "world/Scenario.hpp"
#include "world/TileMap.hpp"

#include <cmath>
#include <iostream>

using namespace chronos;

namespace {

TileMap makeOpenBox(int w, int h) {
    TileMap map(w, h);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            if (x == 0 || y == 0 || x == w - 1 || y == h - 1) {
                map.set(x, y, TileType::Wall);
            } else {
                map.set(x, y, TileType::Floor);
            }
        }
    }
    return map;
}

void W01_BfsContiguousPathAroundWalls() {
    TileMap map = makeOpenBox(10, 8);
    map.set(4, 1, TileType::Wall);
    map.set(4, 2, TileType::Wall);
    map.set(4, 3, TileType::Wall);
    map.set(4, 4, TileType::Wall);

    const TileCoord start{2, 2};
    const TileCoord goal{7, 2};
    const auto path = Navigation::findPath(map, start, goal);

    CHRONOS_ASSERT(!path.empty());
    CHRONOS_ASSERT(path.back() == goal);

    TileCoord prev = start;
    for (const TileCoord& step : path) {
        CHRONOS_ASSERT(map.isWalkable(step));
        const int manhattan = std::abs(step.x - prev.x) + std::abs(step.y - prev.y);
        CHRONOS_ASSERT(manhattan == 1);
        prev = step;
    }

    // Também verifica conectividade do cenário padrão
    const auto scen = Scenario::createDefaultExpedition();
    CHRONOS_ASSERT(Navigation::hasPath(scen.map, scen.map.spawnTile(), scen.map.bossGoalTile()));
}

void W02_IsolatedOrOutOfBoundsReturnsEmpty() {
    TileMap map = makeOpenBox(8, 8);
    // Isolar (6,6)
    map.set(5, 6, TileType::Wall);
    map.set(6, 5, TileType::Wall);

    CHRONOS_ASSERT(Navigation::findPath(map, TileCoord{1, 1}, TileCoord{6, 6}).empty());
    CHRONOS_ASSERT(Navigation::findPath(map, TileCoord{1, 1}, TileCoord{99, 99}).empty());
    CHRONOS_ASSERT(Navigation::findPath(map, TileCoord{-1, 2}, TileCoord{3, 3}).empty());
    CHRONOS_ASSERT(!map.isWalkable(-1, 0));
    CHRONOS_ASSERT(!map.isWalkable(8, 8));
}

void W03_MovementNeverCrossesWall() {
    TileMap map = makeOpenBox(8, 5);
    map.set(4, 1, TileType::Wall);
    map.set(4, 2, TileType::Wall);
    map.set(4, 3, TileType::Wall);

    Vec2 pos = tileCenter(TileCoord{2, 2});
    const Vec2 target = tileCenter(TileCoord{6, 2});
    for (int i = 0; i < 120; ++i) {
        pos = Navigation::moveTowards(map, pos, target, 5.0f, 1.0f / 30.0f);
        CHRONOS_ASSERT(map.isWalkablePos(pos));
        CHRONOS_ASSERT(pos.x < 4.0f); // Nunca atravessa a parede em x=4
    }
}

void A01_HeroExploresAutonomously() {
    auto scen = Scenario::createDefaultExpedition();
    WorldState ws = scen.initialWorld;
    const Vec2 initialPos = ws.hero.pos;

    for (int i = 0; i < 30; ++i) {
        Simulation::step(ws, scen.map);
    }

    CHRONOS_ASSERT(ws.hero.state == HeroState::Exploring || ws.hero.state == HeroState::Fighting);
    CHRONOS_ASSERT(distance(initialPos, ws.hero.pos) > 1.0f);
}

void A02_HeroEngagesNearbyEnemy() {
    TileMap map = makeOpenBox(12, 7);
    map.setSpawnTile(TileCoord{1, 3});
    map.setSanctuaryTile(TileCoord{1, 3});
    map.setBossGoalTile(TileCoord{10, 3});

    WorldState ws;
    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{2, 3});
    ws.hero.hp = 100;

    Enemy sentinel;
    sentinel.id = 10;
    sentinel.type = EnemyType::Sentinel;
    sentinel.pos = tileCenter(TileCoord{5, 3});
    sentinel.homePos = sentinel.pos;
    sentinel.hp = 30;
    sentinel.maxHp = 30;
    sentinel.damage = 8;
    sentinel.attackIntervalTicks = 36;
    ws.enemies.push_back(sentinel);

    Simulation::step(ws, map);
    CHRONOS_ASSERT(ws.hero.state == HeroState::Fighting);
    CHRONOS_ASSERT(ws.hero.targetEnemyId == 10);
}

void A03_HeroFleesAtLowHpAndResumes() {
    TileMap map = makeOpenBox(16, 7);
    map.set(1, 3, TileType::Sanctuary);
    map.setSpawnTile(TileCoord{1, 3});
    map.setSanctuaryTile(TileCoord{1, 3});
    map.setBossGoalTile(TileCoord{14, 3});

    WorldState ws;
    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{8, 3});
    ws.hero.hp = 30; // <= kHeroFleeHpThreshold

    Enemy sentinel;
    sentinel.id = 10;
    sentinel.pos = tileCenter(TileCoord{11, 3});
    sentinel.homePos = sentinel.pos;
    sentinel.hp = 30;
    sentinel.maxHp = 30;
    sentinel.damage = 0;
    sentinel.attackIntervalTicks = 36;
    sentinel.aggroRange = Config::kSentinelAggroRangeTiles;
    sentinel.leashRange = Config::kSentinelLeashRangeTiles;
    sentinel.speed = Config::kSentinelSpeedTilesPerSec;
    ws.enemies.push_back(sentinel);

    Simulation::step(ws, map);
    CHRONOS_ASSERT(ws.hero.state == HeroState::Fleeing);

    // Simular até chegar no santuário e curar até 90 HP
    for (int i = 0; i < 400; ++i) {
        Simulation::step(ws, map);
        if (ws.hero.state == HeroState::Exploring && ws.hero.hp >= Config::kHeroSanctuaryTargetHp) {
            break;
        }
    }
    CHRONOS_ASSERT(ws.hero.hp >= Config::kHeroSanctuaryTargetHp);
    CHRONOS_ASSERT(ws.hero.state == HeroState::Exploring || ws.hero.state == HeroState::Fighting);
}

void A04_SanctuaryHealsUpToTargetAndStops() {
    TileMap map = makeOpenBox(8, 5);
    map.set(2, 2, TileType::Sanctuary);
    map.setSpawnTile(TileCoord{2, 2});
    map.setSanctuaryTile(TileCoord{2, 2});
    map.setBossGoalTile(TileCoord{6, 2});

    WorldState ws;
    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{2, 2});
    ws.hero.hp = 50;
    ws.hero.state = HeroState::Resting;

    for (int i = 0; i < 120; ++i) {
        Simulation::step(ws, map);
        if (ws.hero.state == HeroState::Exploring) {
            break;
        }
    }

    CHRONOS_ASSERT(ws.hero.hp >= Config::kHeroSanctuaryTargetHp);
    CHRONOS_ASSERT(ws.hero.hp <= ws.hero.maxHp);
    CHRONOS_ASSERT(ws.hero.state == HeroState::Exploring);
}

void A05_RemovedTargetAndBlockedFleeFallback() {
    TileMap map = makeOpenBox(9, 5);
    map.set(1, 2, TileType::Sanctuary);
    map.setSanctuaryTile(TileCoord{1, 2});
    // Bloquear acesso ao santuário
    map.set(3, 1, TileType::Wall);
    map.set(3, 2, TileType::Wall);
    map.set(3, 3, TileType::Wall);
    map.setBossGoalTile(TileCoord{7, 2});

    WorldState ws;
    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{5, 2});
    ws.hero.hp = 25; // Baixa vida, mas rota ao santuário está bloqueada
    ws.hero.targetEnemyId = 999; // Alvo inexistente

    Enemy e;
    e.id = 15;
    e.pos = tileCenter(TileCoord{6, 2});
    e.homePos = e.pos;
    e.hp = 30;
    e.maxHp = 30;
    e.damage = 5;
    e.attackIntervalTicks = 36;
    ws.enemies.push_back(e);

    Simulation::step(ws, map);
    // Sem rota de fuga possível, deve usar fallback de combate sem crashar
    CHRONOS_ASSERT(ws.hero.state == HeroState::Fighting);
    CHRONOS_ASSERT(ws.hero.targetEnemyId == 15);
}

void A06_EquidistantEnemiesTieBreakById() {
    TileMap map = makeOpenBox(11, 7);
    map.setBossGoalTile(TileCoord{9, 3});

    WorldState ws;
    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{5, 3});
    ws.hero.hp = 100;

    Enemy e1;
    e1.id = 20;
    e1.pos = tileCenter(TileCoord{5, 1}); // dist 2
    e1.homePos = e1.pos;
    e1.hp = 30;
    e1.maxHp = 30;

    Enemy e2;
    e2.id = 12;
    e2.pos = tileCenter(TileCoord{5, 5}); // dist 2
    e2.homePos = e2.pos;
    e2.hp = 30;
    e2.maxHp = 30;

    ws.enemies.push_back(e1);
    ws.enemies.push_back(e2);

    HeroAI::update(ws, map);
    CHRONOS_ASSERT(ws.hero.state == HeroState::Fighting);
    CHRONOS_ASSERT(ws.hero.targetEnemyId == 12); // Menor ID vence empate
}

void C01_CombatDamageAndCooldown() {
    TileMap map = makeOpenBox(8, 5);
    map.setBossGoalTile(TileCoord{6, 2});

    WorldState ws;
    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{3, 2});
    ws.hero.hp = 100;

    Enemy e;
    e.id = 10;
    e.pos = tileCenter(TileCoord{4, 2}); // dist 1.0 <= range
    e.homePos = e.pos;
    e.hp = 30;
    e.maxHp = 30;
    e.damage = 8;
    e.attackIntervalTicks = Config::kSentinelAttackCooldownTicks;
    e.attackRange = Config::kSentinelAttackRangeTiles;
    ws.enemies.push_back(e);

    // Tick 1: ambos atacam
    Simulation::step(ws, map);
    CHRONOS_ASSERT(ws.enemies[0].hp == 30 - Config::kHeroAttackDamage);
    CHRONOS_ASSERT(ws.hero.hp == 100 - 8);

    // Ticks 2..24: herói em cooldown, não causa dano extra
    for (int i = 0; i < Config::kHeroAttackCooldownTicks - 1; ++i) {
        Simulation::step(ws, map);
    }
    CHRONOS_ASSERT(ws.enemies[0].hp == 30 - Config::kHeroAttackDamage);

    // Próximo tick: herói ataca de novo e mata sentinela (30 - 15 - 15 = 0)
    Simulation::step(ws, map);
    CHRONOS_ASSERT(ws.enemies[0].hp == 0);
    CHRONOS_ASSERT(!ws.enemies[0].alive);
}

void C02_NoAttackOutOfRangeOrDead() {
    TileMap map = makeOpenBox(12, 5);

    WorldState ws;
    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{2, 2});
    ws.hero.hp = 100;
    ws.hero.state = HeroState::Fighting;
    ws.hero.targetEnemyId = 10;

    Enemy e;
    e.id = 10;
    e.pos = tileCenter(TileCoord{9, 2}); // Muito longe
    e.homePos = e.pos;
    e.hp = 30;
    e.maxHp = 30;
    e.damage = 8;
    e.attackIntervalTicks = 30;
    e.attackRange = 1.2f;
    ws.enemies.push_back(e);

    Combat::resolveAttacks(ws);
    CHRONOS_ASSERT(ws.enemies[0].hp == 30);
    CHRONOS_ASSERT(ws.hero.hp == 100);

    // Morto no alcance não ataca
    ws.enemies[0].pos = tileCenter(TileCoord{3, 2});
    ws.enemies[0].alive = false;
    Combat::resolveAttacks(ws);
    CHRONOS_ASSERT(ws.hero.hp == 100);
}

void C03_PotionHealsClampedAndSingleUse() {
    WorldState ws;
    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{3, 3});
    ws.hero.hp = 75;
    ws.hero.maxHp = 100;

    Item potion;
    potion.id = 50;
    potion.tile = TileCoord{3, 3};
    potion.pos = tileCenter(potion.tile);
    potion.healAmount = 30;
    ws.items.push_back(potion);

    Combat::resolveItems(ws);
    CHRONOS_ASSERT(ws.hero.hp == 100); // Clamp em 100, não 105
    CHRONOS_ASSERT(ws.items[0].consumed);

    ws.hero.hp = 50;
    Combat::resolveItems(ws);
    CHRONOS_ASSERT(ws.hero.hp == 50); // Não coleta novamente
}

void C04_TrapPhasesAndSingleDamagePerPulse() {
    WorldState ws;
    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{5, 5});
    ws.hero.hp = 100;

    Trap trap;
    trap.id = 20;
    trap.tile = TileCoord{5, 5};
    trap.damage = 35;
    trap.cycleTick = Config::kTrapInactiveTicks - 2;
    ws.traps.push_back(trap);

    // Avança na fase inativa e aviso: sem dano
    for (int i = 0; i < Config::kTrapWarningTicks + 1; ++i) {
        Combat::updateTraps(ws);
        Combat::resolveAttacks(ws);
        CHRONOS_ASSERT(ws.traps[0].phase != TrapPhase::Active);
        CHRONOS_ASSERT(ws.hero.hp == 100);
    }

    // Entra em fase ativa: aplica 35 uma única vez durante todos os ticks ativos
    for (int i = 0; i < Config::kTrapActiveTicks; ++i) {
        Combat::updateTraps(ws);
        Combat::resolveAttacks(ws);
        CHRONOS_ASSERT(ws.traps[0].phase == TrapPhase::Active);
        CHRONOS_ASSERT(ws.hero.hp == 65);
    }

    // Sai da fase ativa e completa próximo ciclo até nova fase ativa: aplica novamente
    for (int i = 0; i < Config::kTrapInactiveTicks + Config::kTrapWarningTicks + 1; ++i) {
        Combat::updateTraps(ws);
        Combat::resolveAttacks(ws);
    }
    CHRONOS_ASSERT(ws.traps[0].phase == TrapPhase::Active);
    CHRONOS_ASSERT(ws.hero.hp == 30);
}

void C05_OverkillClampsToZeroAndDead() {
    WorldState ws;
    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{2, 2});
    ws.hero.hp = 10;

    Trap trap;
    trap.id = 30;
    trap.tile = TileCoord{2, 2};
    trap.phase = TrapPhase::Active;
    trap.damage = 35;
    ws.traps.push_back(trap);

    Combat::resolveAttacks(ws);
    CHRONOS_ASSERT(ws.hero.hp == 0);
    CHRONOS_ASSERT(ws.hero.state == HeroState::Dead);
    CHRONOS_ASSERT(ws.heroDead);
}

} // namespace

int main() {
    int passed = 0;
    try {
        RUN_TEST(W01_BfsContiguousPathAroundWalls);
        RUN_TEST(W02_IsolatedOrOutOfBoundsReturnsEmpty);
        RUN_TEST(W03_MovementNeverCrossesWall);
        RUN_TEST(A01_HeroExploresAutonomously);
        RUN_TEST(A02_HeroEngagesNearbyEnemy);
        RUN_TEST(A03_HeroFleesAtLowHpAndResumes);
        RUN_TEST(A04_SanctuaryHealsUpToTargetAndStops);
        RUN_TEST(A05_RemovedTargetAndBlockedFleeFallback);
        RUN_TEST(A06_EquidistantEnemiesTieBreakById);
        RUN_TEST(C01_CombatDamageAndCooldown);
        RUN_TEST(C02_NoAttackOutOfRangeOrDead);
        RUN_TEST(C03_PotionHealsClampedAndSingleUse);
        RUN_TEST(C04_TrapPhasesAndSingleDamagePerPulse);
        RUN_TEST(C05_OverkillClampsToZeroAndDead);
    } catch (const std::exception& ex) {
        std::cerr << "[FAIL] " << ex.what() << "\n";
        return 1;
    }
    std::cout << "test_simulation: " << passed << " passed.\n";
    return 0;
}
