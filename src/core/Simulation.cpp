#include "core/Simulation.hpp"

#include "core/Config.hpp"
#include "systems/Combat.hpp"
#include "systems/HeroAI.hpp"
#include "systems/Navigation.hpp"

#include <algorithm>

namespace chronos {

namespace {

void moveHero(WorldState& world, const TileMap& map) {
    Hero& hero = world.hero;
    if (hero.hp <= 0 || hero.state == HeroState::Dead || hero.state == HeroState::Resting) {
        return;
    }

    const float dt = static_cast<float>(Config::kFixedStepSeconds);

    // Se em combate e já no alcance do alvo, fica parado atacando
    if (hero.state == HeroState::Fighting && hero.targetEnemyId != 0) {
        for (const Enemy& e : world.enemies) {
            if (e.id == hero.targetEnemyId && e.alive) {
                if (distance(hero.pos, e.pos) <= Config::kHeroAttackRangeTiles * 0.9f) {
                    return;
                }
                break;
            }
        }
    }

    if (hero.pathIndex < hero.path.size()) {
        const TileCoord nextTile = hero.path[hero.pathIndex];
        const Vec2 target = tileCenter(nextTile);
        const float speed = (hero.personality == HeroPersonality::Curious)
                                ? 2.75f
                                : Config::kHeroSpeedTilesPerSec;
        hero.pos = Navigation::moveTowards(map, hero.pos, target, speed, dt);
        if (distance(hero.pos, target) < 0.08f) {
            hero.pos = target;
            hero.pathIndex++;
        }
    }
}

void updateEnemies(WorldState& world, const TileMap& map) {
    const Hero& hero = world.hero;
    const float dt = static_cast<float>(Config::kFixedStepSeconds);
    const bool heroAlive = (hero.hp > 0 && hero.state != HeroState::Dead);

    for (Enemy& e : world.enemies) {
        if (!e.alive) {
            continue;
        }
        if (e.attackCooldownTicks > 0) {
            e.attackCooldownTicks--;
        }
        if (e.stunnedTicks > 0) {
            e.stunnedTicks--;
            continue;
        }

        if (!heroAlive) {
            e.aggroed = false;
            continue;
        }

        const float distToHero = distance(e.pos, hero.pos);
        const float distFromHome = distance(e.pos, e.homePos);

        if (distToHero <= e.aggroRange && distFromHome < e.leashRange - 0.2f && !map.isSanctuary(worldToTile(hero.pos))) {
            e.aggroed = true;
        } else if (distFromHome >= e.leashRange - 0.1f || distToHero > e.leashRange || map.isSanctuary(worldToTile(hero.pos))) {
            e.aggroed = false;
        }

        if (e.aggroed) {
            if (distToHero > e.attackRange * 0.9f) {
                const Vec2 nextPos = Navigation::moveTowards(map, e.pos, hero.pos, e.speed, dt);
                if (!map.isSanctuary(worldToTile(nextPos))) {
                    e.pos = nextPos;
                } else {
                    e.aggroed = false;
                }
            }
        } else if (distance(e.pos, e.homePos) > 0.1f) {
            e.pos = Navigation::moveTowards(map, e.pos, e.homePos, e.speed, dt);
        }
    }
}

} // namespace

void Simulation::step(WorldState& world, const TileMap& map) {
    if (evaluateOutcome(world) != Outcome::Ongoing) {
        return;
    }

    // 1. Timers e armadilhas
    Combat::updateTraps(world);
    if (world.hero.attackCooldownTicks > 0) {
        world.hero.attackCooldownTicks--;
    }

    // 2. IA do herói
    HeroAI::update(world, map);

    // 3. Movimento
    moveHero(world, map);
    updateEnemies(world, map);

    // 4. Interações e coleta
    Combat::resolveItems(world);

    // 5. Armadilhas e ataques
    Combat::resolveAttacks(world);

    // 6. Cura no santuário (se ainda vivo e descansando)
    Combat::resolveSanctuaryHeal(world, map);

    // 7. Incrementar tick
    world.tick++;
}

Outcome Simulation::evaluateOutcome(const WorldState& world) {
    // Morte do herói tem precedência se ambos ocorrerem no mesmo tick
    if (world.heroDead || world.hero.hp <= 0 || world.hero.state == HeroState::Dead) {
        return Outcome::HeroDead;
    }
    if (world.bossDefeated) {
        return Outcome::Victory;
    }
    return Outcome::Ongoing;
}

} // namespace chronos
