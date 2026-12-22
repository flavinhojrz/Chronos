#include "systems/HeroAI.hpp"

#include "core/Config.hpp"
#include "systems/Navigation.hpp"

#include <limits>

namespace chronos {

namespace {

const Enemy* findEnemyById(const WorldState& world, EntityId id) {
    if (id == 0) {
        return nullptr;
    }
    for (const Enemy& e : world.enemies) {
        if (e.id == id && e.alive) {
            return &e;
        }
    }
    return nullptr;
}

const Enemy* findNearestEnemy(const WorldState& world, Vec2 pos, float maxRange) {
    const Enemy* best = nullptr;
    float bestDistSq = maxRange * maxRange;
    for (const Enemy& e : world.enemies) {
        if (!e.alive) {
            continue;
        }
        const float d2 = distanceSq(pos, e.pos);
        if (d2 <= bestDistSq) {
            if (!best || d2 < bestDistSq - 1e-5f || (std::fabs(d2 - bestDistSq) <= 1e-5f && e.id < best->id)) {
                best = &e;
                bestDistSq = d2;
            }
        }
    }
    return best;
}

const Item* findNearestReachablePotion(const WorldState& world, const TileMap& map,
                                       TileCoord fromTile, Vec2 fromPos, float maxRange) {
    const Item* best = nullptr;
    float bestDistSq = maxRange * maxRange;
    for (const Item& item : world.items) {
        if (item.consumed || item.type != ItemType::Potion) {
            continue;
        }
        const float d2 = distanceSq(fromPos, item.pos);
        if (d2 > bestDistSq) {
            continue;
        }
        if (!Navigation::hasPath(map, fromTile, item.tile)) {
            continue;
        }
        if (!best || d2 < bestDistSq - 1e-5f || (std::fabs(d2 - bestDistSq) <= 1e-5f && item.id < best->id)) {
            best = &item;
            bestDistSq = d2;
        }
    }
    return best;
}

void setPathTo(Hero& hero, const TileMap& map, TileCoord goal, bool avoidTraps) {
    const TileCoord start = worldToTile(hero.pos);
    if (hero.goalTile == goal && hero.pathIndex < hero.path.size()) {
        return;
    }
    hero.goalTile = goal;
    hero.path = Navigation::findPath(map, start, goal, avoidTraps);
    if (hero.path.empty() && avoidTraps && start != goal) {
        hero.path = Navigation::findPath(map, start, goal, false);
    }
    hero.pathIndex = 0;
}

} // namespace

void HeroAI::update(WorldState& world, const TileMap& map) {
    Hero& hero = world.hero;
    if (hero.hp <= 0 || hero.state == HeroState::Dead) {
        hero.state = HeroState::Dead;
        hero.targetEnemyId = 0;
        hero.targetItemId = 0;
        hero.path.clear();
        hero.intent = "Morto";
        return;
    }

    const TileCoord heroTile = worldToTile(hero.pos);

    // Parâmetros por personalidade (V0.4)
    int fleeThreshold = Config::kHeroFleeHpThreshold;
    int resumeThreshold = Config::kHeroResumeHpThreshold;
    float aggroRange = Config::kHeroAggroRangeTiles;
    float potionSeekRange = Config::kHeroPotionSeekRangeTiles;
    int usePotionThreshold = Config::kHeroUsePotionHpThreshold;

    if (hero.personality == HeroPersonality::Brave) {
        fleeThreshold = 15;
        resumeThreshold = 40;
        aggroRange = 6.0f;
    } else if (hero.personality == HeroPersonality::Prudent) {
        fleeThreshold = 45;
        resumeThreshold = 75;
        potionSeekRange = 7.0f;
    } else if (hero.personality == HeroPersonality::Curious) {
        potionSeekRange = 8.0f;
        usePotionThreshold = 90;
    }

    // Revalidar inimigo alvo
    const Enemy* targetEnemy = findEnemyById(world, hero.targetEnemyId);
    if (!targetEnemy) {
        hero.targetEnemyId = 0;
    }

    // Buscar inimigo próximo no raio de aggro
    const Enemy* nearbyEnemy = findNearestEnemy(world, hero.pos, aggroRange);

    // Checar se está preso (sem progresso por kHeroStuckTimeoutTicks)
    if (hero.state == HeroState::Exploring || hero.state == HeroState::Fleeing) {
        if (distance(hero.pos, hero.lastProgressPos) < 0.05f) {
            hero.stuckTicks++;
        } else {
            hero.stuckTicks = 0;
            hero.lastProgressPos = hero.pos;
        }
        if (hero.stuckTicks >= Config::kHeroStuckTimeoutTicks) {
            hero.path.clear();
            hero.pathIndex = 0;
            hero.stuckTicks = 0;
            hero.lastProgressPos = hero.pos;
        }
    } else {
        hero.stuckTicks = 0;
        hero.lastProgressPos = hero.pos;
    }

    // Transições de descanso no santuário
    if (hero.state == HeroState::Resting) {
        if (nearbyEnemy != nullptr && distance(hero.pos, nearbyEnemy->pos) <= nearbyEnemy->aggroRange) {
            if (hero.hp <= fleeThreshold) {
                hero.state = HeroState::Fleeing;
            } else {
                hero.state = HeroState::Fighting;
                hero.targetEnemyId = nearbyEnemy->id;
            }
        } else if (hero.hp >= Config::kHeroSanctuaryTargetHp) {
            hero.state = HeroState::Exploring;
            hero.path.clear();
            hero.intent = "Explorando rumo à Câmara";
        } else {
            hero.intent = "Descansando no Santuário";
            return;
        }
    }

    // Avaliar necessidade de fuga
    if (hero.hp <= fleeThreshold && hero.state != HeroState::Fleeing) {
        const Item* escapePotion = findNearestReachablePotion(world, map, heroTile, hero.pos, 100.0f);
        const bool canReachSanctuary = Navigation::hasPath(map, heroTile, map.sanctuaryTile()) || heroTile == map.sanctuaryTile();
        if (escapePotion != nullptr || canReachSanctuary) {
            hero.state = HeroState::Fleeing;
            hero.targetEnemyId = 0;
            hero.path.clear();
        }
    }

    // Comportamento por estado
    if (hero.state == HeroState::Fleeing) {
        // Se já está seguro e com HP suficiente
        if (hero.hp >= resumeThreshold && nearbyEnemy == nullptr) {
            hero.state = HeroState::Exploring;
            hero.path.clear();
            hero.intent = "Retomando exploração";
        } else {
            // Procura poção alcançável primeiro
            const Item* potion = findNearestReachablePotion(world, map, heroTile, hero.pos, 100.0f);
            if (potion != nullptr) {
                hero.targetItemId = potion->id;
                setPathTo(hero, map, potion->tile, true);
                hero.intent = "Recuando para poção";
                return;
            }

            // Senão, vai para o santuário
            if (map.isSanctuary(heroTile) && nearbyEnemy == nullptr) {
                hero.state = HeroState::Resting;
                hero.path.clear();
                hero.intent = "Descansando no Santuário";
                return;
            }

            if (Navigation::hasPath(map, heroTile, map.sanctuaryTile()) || heroTile == map.sanctuaryTile()) {
                setPathTo(hero, map, map.sanctuaryTile(), false);
                hero.intent = "Recuando para o Santuário";
                return;
            }

            // Fallback sem softlock: fuga inviável -> último recurso de combate
            const Enemy* fallbackEnemy = findNearestEnemy(world, hero.pos, std::numeric_limits<float>::max());
            if (fallbackEnemy != nullptr) {
                hero.state = HeroState::Fighting;
                hero.targetEnemyId = fallbackEnemy->id;
                hero.path.clear();
                hero.intent = "Sem rota de fuga: lutando!";
            } else {
                hero.state = HeroState::Exploring;
                hero.intent = "Explorando";
            }
            return;
        }
    }

    if (hero.state == HeroState::Fighting) {
        if (nearbyEnemy != nullptr) {
            if (!targetEnemy || distance(hero.pos, targetEnemy->pos) > Config::kHeroAggroRangeTiles + 1.5f) {
                hero.targetEnemyId = nearbyEnemy->id;
                targetEnemy = nearbyEnemy;
            }
        }

        if (!targetEnemy) {
            hero.state = HeroState::Exploring;
            hero.targetEnemyId = 0;
            hero.path.clear();
        } else {
            const TileCoord enemyTile = worldToTile(targetEnemy->pos);
            setPathTo(hero, map, enemyTile, false);
            hero.intent = (targetEnemy->type == EnemyType::Guardian)
                              ? "Combatendo o Guardião"
                              : (targetEnemy->type == EnemyType::ShadowWatcher
                                     ? "Combatendo Vigia Sombrio"
                                     : "Combatendo Sentinela");
            return;
        }
    }

    // Estado Exploring
    if (nearbyEnemy != nullptr) {
        hero.state = HeroState::Fighting;
        hero.targetEnemyId = nearbyEnemy->id;
        hero.path.clear();
        hero.intent = (nearbyEnemy->type == EnemyType::Guardian)
                          ? "Combatendo o Guardião"
                          : (nearbyEnemy->type == EnemyType::ShadowWatcher
                                 ? "Combatendo Vigia Sombrio"
                                 : "Combatendo Sentinela");
        return;
    }

    // Se HP abaixo do limiar da personalidade e há poção próxima acessível, vai coletar
    if (hero.hp < usePotionThreshold) {
        const Item* potion = findNearestReachablePotion(world, map, heroTile, hero.pos, potionSeekRange);
        if (potion != nullptr) {
            hero.targetItemId = potion->id;
            setPathTo(hero, map, potion->tile, false);
            hero.intent = "Buscando poção";
            return;
        }
    }

    hero.targetItemId = 0;
    setPathTo(hero, map, map.bossGoalTile(), false);
    hero.intent = "Explorando rumo à Câmara";
}

} // namespace chronos
