#include "world/Scenario.hpp"

#include "core/Config.hpp"

#include <string>
#include <vector>

namespace chronos {

namespace {

// Mapa 32x20:
// '#' = Wall
// '.' = Floor
// 'S' = Spawn + Sanctuary
// 'H' = Sanctuary (cura)
// 'T' = TrapFloor (armadilha pulsante)
// 'G' = BossGoal (Câmara do Guardião)
const std::vector<std::string> kLayout1 = {
    "################################",
    "#......#..........#............#",
    "#.VHHH.#..........#............#",
    "#.HSSH.#....##....#...####.....#",
    "#.HHHH............#............#",
    "#......#..........#............#",
    "#...####....##.........##......#",
    "#...........##....#............#",
    "#.................#....##......#",
    "#.................T............#",
    "#.................#.........G..#",
    "#...........##....#....##......#",
    "#...........##.........##......#",
    "#......#..........#............#",
    "#......#....##....#...####.....#",
    "#......#..........T............#",
    "#.................#............#",
    "#......#..........#............#",
    "#......#.......................#",
    "################################"
};

// Layout 2: Corredor das Lâminas (estreito, 3 armadilhas e Vigia Sombrio)
const std::vector<std::string> kLayout2 = {
    "################################",
    "#......#.......................#",
    "#.VHHH.#..####....####....###..#",
    "#.HSSH....#..........#.........#",
    "#.HHHH.#..#..######..#....##...#",
    "#......#..#..........#.........#",
    "####.###..####.T..####...####..#",
    "#..............#...............#",
    "#......######..#..#######......#",
    "#...........T..........T.......#",
    "#......######..#..#######...G..#",
    "#..............#...............#",
    "####.###..####....####...####..#",
    "#......#.......................#",
    "#......#..####....####....###..#",
    "#......#.......................#",
    "#......#########################",
    "#..............................#",
    "#..............................#",
    "################################"
};

// Layout 3: Câmara Dupla (duas rotas paralelas e 2 Vigias Sombrios)
const std::vector<std::string> kLayout3 = {
    "################################",
    "#......#.......................#",
    "#.VHHH.#....###.......###......#",
    "#.HSSH.#.......................#",
    "#.HHHH.......T...........#.....#",
    "#......#....###.......###......#",
    "#..#####.................#.....#",
    "#..........#####...#####.......#",
    "#..........#...........#.......#",
    "#..........#...........#....G..#",
    "#..........#...........#.......#",
    "#..........#####...#####.......#",
    "#..#####.................#.....#",
    "#......#....###.......###......#",
    "#............T...........#.....#",
    "#......#....###.......###......#",
    "#......#.......................#",
    "#......#.......................#",
    "#..............................#",
    "################################"
};

TileMap buildMapFromStrings(const std::vector<std::string>& rows) {
    const int h = static_cast<int>(rows.size());
    const int w = h > 0 ? static_cast<int>(rows[0].size()) : 0;
    TileMap map(w, h);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const char ch = rows[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
            switch (ch) {
            case '#':
                map.set(x, y, TileType::Wall);
                break;
            case 'S':
                map.set(x, y, TileType::Spawn);
                map.setSpawnTile(TileCoord{x, y});
                map.setSanctuaryTile(TileCoord{x, y});
                break;
            case 'H':
                map.set(x, y, TileType::Sanctuary);
                break;
            case 'V':
                map.set(x, y, TileType::Tavern);
                break;
            case 'T':
                map.set(x, y, TileType::TrapFloor);
                break;
            case 'G':
                map.set(x, y, TileType::BossGoal);
                map.setBossGoalTile(TileCoord{x, y});
                break;
            case '.':
            default:
                map.set(x, y, TileType::Floor);
                break;
            }
        }
    }
    return map;
}

Enemy makeSentinel(EntityId id, TileCoord tile) {
    Enemy e;
    e.id = id;
    e.type = EnemyType::Sentinel;
    e.pos = tileCenter(tile);
    e.homePos = e.pos;
    e.hp = Config::kSentinelMaxHp;
    e.maxHp = Config::kSentinelMaxHp;
    e.damage = Config::kSentinelAttackDamage;
    e.attackIntervalTicks = Config::kSentinelAttackCooldownTicks;
    e.attackCooldownTicks = 0;
    e.attackRange = Config::kSentinelAttackRangeTiles;
    e.aggroRange = Config::kSentinelAggroRangeTiles;
    e.leashRange = Config::kSentinelLeashRangeTiles;
    e.speed = Config::kSentinelSpeedTilesPerSec;
    e.alive = true;
    return e;
}

Enemy makeShadowWatcher(EntityId id, TileCoord tile) {
    Enemy e;
    e.id = id;
    e.type = EnemyType::ShadowWatcher;
    e.pos = tileCenter(tile);
    e.homePos = e.pos;
    e.hp = Config::kShadowWatcherMaxHp;
    e.maxHp = Config::kShadowWatcherMaxHp;
    e.damage = Config::kShadowWatcherAttackDamage;
    e.attackIntervalTicks = Config::kShadowWatcherAttackCooldownTicks;
    e.attackCooldownTicks = 0;
    e.attackRange = Config::kShadowWatcherAttackRangeTiles;
    e.aggroRange = Config::kShadowWatcherAggroRangeTiles;
    e.leashRange = Config::kShadowWatcherLeashRangeTiles;
    e.speed = Config::kShadowWatcherSpeedTilesPerSec;
    e.alive = true;
    return e;
}

Enemy makeGuardian(EntityId id, TileCoord tile) {
    Enemy e;
    e.id = id;
    e.type = EnemyType::Guardian;
    e.pos = tileCenter(tile);
    e.homePos = e.pos;
    e.hp = Config::kGuardianMaxHp;
    e.maxHp = Config::kGuardianMaxHp;
    e.damage = Config::kGuardianAttackDamage;
    e.attackIntervalTicks = Config::kGuardianAttackCooldownTicks;
    e.attackCooldownTicks = 0;
    e.attackRange = Config::kGuardianAttackRangeTiles;
    e.aggroRange = Config::kGuardianAggroRangeTiles;
    e.leashRange = Config::kGuardianLeashRangeTiles;
    e.speed = Config::kGuardianSpeedTilesPerSec;
    e.alive = true;
    return e;
}

} // namespace

std::string Scenario::layoutName(int layoutIndex) {
    switch (layoutIndex) {
    case 1:
        return "Corredor das Laminas";
    case 2:
        return "Camara Dupla";
    case 0:
    default:
        return "Santuario das Cinzas";
    }
}

ScenarioData Scenario::createDefaultExpedition() {
    return createExpedition(0, HeroPersonality::Balanced);
}

ScenarioData Scenario::createExpedition(int layoutIndex, HeroPersonality personality) {
    const int idx = (layoutIndex >= 0 && layoutIndex < kLayoutCount) ? layoutIndex : 0;
    ScenarioData data;
    if (idx == 1) {
        data.map = buildMapFromStrings(kLayout2);
    } else if (idx == 2) {
        data.map = buildMapFromStrings(kLayout3);
    } else {
        data.map = buildMapFromStrings(kLayout1);
    }

    WorldState& ws = data.initialWorld;
    ws.tick = 0;
    ws.nextEntityId = 10;

    ws.hero.id = 1;
    ws.hero.pos = tileCenter(data.map.spawnTile());
    ws.hero.personality = personality;
    ws.hero.maxHp = Config::kHeroMaxHp + (personality == HeroPersonality::Prudent ? 15 : 0);
    ws.hero.hp = ws.hero.maxHp;
    ws.hero.bonusDamage = (personality == HeroPersonality::Brave) ? 3 : 0;
    ws.hero.state = HeroState::Exploring;
    ws.hero.goalTile = data.map.bossGoalTile();
    ws.hero.lastProgressPos = ws.hero.pos;
    ws.hero.intent = "Explorando rumo à Câmara";
    pushWorldEvent(ws, "Taverna: elimine os guardas e o Guardiao!");

    if (idx == 1) {
        ws.enemies.push_back(makeShadowWatcher(ws.nextEntityId++, TileCoord{14, 9}));
        ws.enemies.push_back(makeSentinel(ws.nextEntityId++, TileCoord{22, 9}));
        ws.enemies.push_back(makeGuardian(ws.nextEntityId++, TileCoord{27, 10}));
    } else if (idx == 2) {
        ws.enemies.push_back(makeShadowWatcher(ws.nextEntityId++, TileCoord{15, 5}));
        ws.enemies.push_back(makeShadowWatcher(ws.nextEntityId++, TileCoord{15, 14}));
        ws.enemies.push_back(makeSentinel(ws.nextEntityId++, TileCoord{22, 9}));
        ws.enemies.push_back(makeGuardian(ws.nextEntityId++, TileCoord{27, 9}));
    } else {
        // Layout padrão (inalterado para preservar equilíbrio e testes MVP)
        ws.enemies.push_back(makeSentinel(ws.nextEntityId++, TileCoord{11, 9}));
        ws.enemies.push_back(makeSentinel(ws.nextEntityId++, TileCoord{21, 9}));
        ws.enemies.push_back(makeGuardian(ws.nextEntityId++, TileCoord{27, 10}));
    }

    for (const Enemy& e : ws.enemies) {
        if (e.type != EnemyType::Guardian) {
            ws.questGuardsTotal++;
        }
    }

    // Armadilhas nas Ruínas (tiles marcados com 'T')
    for (int y = 0; y < data.map.height(); ++y) {
        for (int x = 0; x < data.map.width(); ++x) {
            if (data.map.at(x, y) == TileType::TrapFloor) {
                Trap trap;
                trap.id = ws.nextEntityId++;
                trap.tile = TileCoord{x, y};
                trap.phase = TrapPhase::Inactive;
                trap.cycleTick = 0;
                trap.damage = Config::kTrapDamage;
                ws.traps.push_back(trap);
            }
        }
    }

    // Poção nativa no Caminho (pequeno desvio)
    Item potion;
    potion.id = ws.nextEntityId++;
    potion.type = ItemType::Potion;
    potion.origin = ItemOrigin::Native;
    potion.tile = (idx == 1) ? TileCoord{12, 3} : TileCoord{10, 4};
    potion.pos = tileCenter(potion.tile);
    potion.healAmount = Config::kPotionHealAmount;
    potion.consumed = false;
    ws.items.push_back(potion);

    return data;
}

ScenarioData Scenario::createRescueFixture() {
    // Fixture para M02: corredor estreito com herói em vida baixa prestes a cruzar armadilha letal.
    // Sem intervenção, o herói pisa na armadilha ativa e morre.
    // Com rewind + pausa + poção temporal antes da armadilha, o herói coleta a poção, cura +30 HP e sobrevive.
    const std::vector<std::string> layout = {
        "############",
        "#S....T...G#",
        "#..........#",
        "############"
    };
    ScenarioData data;
    data.map = buildMapFromStrings(layout);

    WorldState& ws = data.initialWorld;
    ws.tick = 0;
    ws.nextEntityId = 10;

    ws.hero.id = 1;
    ws.hero.pos = tileCenter(TileCoord{1, 1});
    ws.hero.hp = 35; // Exatamente letal para uma armadilha de 35 de dano
    ws.hero.maxHp = Config::kHeroMaxHp;
    ws.hero.state = HeroState::Exploring;
    ws.hero.goalTile = data.map.bossGoalTile();
    ws.hero.lastProgressPos = ws.hero.pos;
    ws.hero.intent = "Explorando corredor";

    Trap trap;
    trap.id = ws.nextEntityId++;
    trap.tile = TileCoord{6, 1};
    trap.phase = TrapPhase::Inactive;
    trap.cycleTick = 10; // Calibrado para ativar quando o herói cruzar o tile 6
    trap.damage = Config::kTrapDamage;
    ws.traps.push_back(trap);

    Enemy boss = makeGuardian(ws.nextEntityId++, TileCoord{10, 1});
    boss.hp = 15;
    ws.enemies.push_back(boss);

    return data;
}

} // namespace chronos
