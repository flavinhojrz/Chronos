#include "systems/Combat.hpp"

#include "core/Config.hpp"

#include <algorithm>
#include <vector>

namespace chronos {

void Combat::updateTraps(WorldState& world) {
    for (Trap& trap : world.traps) {
        const TrapPhase prevPhase = trap.phase;
        trap.cycleTick = (trap.cycleTick + 1) % Config::kTrapCycleTicks;

        if (trap.cycleTick < Config::kTrapInactiveTicks) {
            trap.phase = TrapPhase::Inactive;
        } else if (trap.cycleTick < Config::kTrapInactiveTicks + Config::kTrapWarningTicks) {
            trap.phase = TrapPhase::Warning;
        } else {
            trap.phase = TrapPhase::Active;
        }

        if (prevPhase == TrapPhase::Active && trap.phase != TrapPhase::Active) {
            trap.hitInCurrentPulse.clear();
        }
    }
}

void Combat::resolveItems(WorldState& world) {
    Hero& hero = world.hero;
    if (hero.hp <= 0 || hero.state == HeroState::Dead) {
        return;
    }

    const TileCoord heroTile = worldToTile(hero.pos);
    for (Item& item : world.items) {
        if (item.consumed) {
            continue;
        }
        if (item.type == ItemType::Potion) {
            const bool onTile = (heroTile == item.tile);
            const bool inRadius = distance(hero.pos, item.pos) <= Config::kPickupRadiusTiles;
            const int useThreshold = (hero.personality == HeroPersonality::Curious)
                                           ? 90
                                           : Config::kHeroUsePotionHpThreshold;
            if ((onTile || inRadius) && hero.hp < useThreshold) {
                item.consumed = true;
                const int prevHp = hero.hp;
                hero.hp = std::min(hero.maxHp, hero.hp + item.healAmount);
                hero.lastHealedTick = world.tick;
                hero.lastHealAmount = hero.hp - prevHp;
                hero.hasHealed = (hero.lastHealAmount > 0);
                if (hero.lastHealAmount > 0) {
                    pushWorldEvent(world, "Heroi usou pocao (+" + std::to_string(hero.lastHealAmount) + " HP)");
                }
                if (hero.targetItemId == item.id) {
                    hero.targetItemId = 0;
                }
            }
        } else if (item.type == ItemType::StasisSeal) {
            bool triggered = false;
            for (const Enemy& e : world.enemies) {
                if (e.alive && distance(e.pos, item.pos) <= Config::kStasisTriggerRadiusTiles) {
                    triggered = true;
                    break;
                }
            }
            if (triggered) {
                item.consumed = true;
                const int stunDuration = (item.healAmount > 0) ? item.healAmount : Config::kStasisDurationTicks;
                int stunnedCount = 0;
                for (Enemy& e : world.enemies) {
                    if (e.alive && distance(e.pos, item.pos) <= Config::kStasisEffectRadiusTiles) {
                        e.stunnedTicks = stunDuration;
                        stunnedCount++;
                    }
                }
                pushWorldEvent(world, "Selo de Estase paralisou " + std::to_string(stunnedCount) + " inimigo(s)");
            }
        }
    }
}

void Combat::resolveAttacks(WorldState& world) {
    Hero& hero = world.hero;
    if (hero.hp <= 0 || hero.state == HeroState::Dead) {
        return;
    }

    // 1. Armadilhas ativas no tick
    const TileCoord heroTile = worldToTile(hero.pos);
    int pendingHeroDamage = 0;
    bool hitByTrap = false;

    for (Trap& trap : world.traps) {
        if (trap.phase != TrapPhase::Active) {
            continue;
        }
        if (heroTile == trap.tile) {
            const bool alreadyHit = std::find(trap.hitInCurrentPulse.begin(),
                                              trap.hitInCurrentPulse.end(),
                                              hero.id) != trap.hitInCurrentPulse.end();
            if (!alreadyHit) {
                trap.hitInCurrentPulse.push_back(hero.id);
                pendingHeroDamage += trap.damage;
                hitByTrap = true;
            }
        }
    }
    if (hitByTrap) {
        pushWorldEvent(world, "Armadilha atingiu Heroi (-35 HP)");
    }

    // 2. Avaliar ataques simultâneos elegíveis antes da aplicação dos danos
    EntityId heroTargetToDamage = 0;
    int heroDamageToDeal = 0;

    if (hero.state == HeroState::Fighting && hero.attackCooldownTicks == 0 && hero.targetEnemyId != 0) {
        for (const Enemy& e : world.enemies) {
            if (e.id == hero.targetEnemyId && e.alive) {
                if (distance(hero.pos, e.pos) <= Config::kHeroAttackRangeTiles) {
                    heroTargetToDamage = e.id;
                    heroDamageToDeal = Config::kHeroAttackDamage + hero.bonusDamage;
                    hero.attackCooldownTicks = Config::kHeroAttackCooldownTicks;
                    hero.lastAttackTick = world.tick;
                    hero.lastAttackTargetPos = e.pos;
                    hero.hasAttacked = true;
                }
                break;
            }
        }
    }

    // Ordenação determinística por ID para inimigos
    std::vector<std::size_t> enemyIndices;
    enemyIndices.reserve(world.enemies.size());
    for (std::size_t i = 0; i < world.enemies.size(); ++i) {
        enemyIndices.push_back(i);
    }
    std::sort(enemyIndices.begin(), enemyIndices.end(), [&world](std::size_t a, std::size_t b) {
        return world.enemies[a].id < world.enemies[b].id;
    });

    for (std::size_t idx : enemyIndices) {
        Enemy& e = world.enemies[idx];
        if (!e.alive || e.stunnedTicks > 0) {
            continue;
        }
        if (e.attackCooldownTicks == 0 && distance(e.pos, hero.pos) <= e.attackRange) {
            pendingHeroDamage += e.damage;
            e.attackCooldownTicks = e.attackIntervalTicks;
            e.lastAttackTick = world.tick;
            e.hasAttacked = true;
        }
    }

    // 3. Aplicar danos simultaneamente antes de checar level-up
    if (pendingHeroDamage > 0) {
        hero.hp = std::max(0, hero.hp - pendingHeroDamage);
        hero.lastDamagedTick = world.tick;
        hero.lastDamageTaken = pendingHeroDamage;
        hero.hasTakenDamage = true;
        if (hero.hp == 0) {
            hero.state = HeroState::Dead;
            world.heroDead = true;
            hero.intent = "Morto";
            pushWorldEvent(world, "O Heroi caiu!");
        }
    }

    if (heroTargetToDamage != 0) {
        for (Enemy& e : world.enemies) {
            if (e.id == heroTargetToDamage && e.alive) {
                e.hp = std::max(0, e.hp - heroDamageToDeal);
                e.lastDamagedTick = world.tick;
                e.lastDamageTaken = heroDamageToDeal;
                e.hasTakenDamage = true;
                if (e.hp == 0) {
                    e.alive = false;
                    int gainedXp = 15;
                    if (e.type == EnemyType::Guardian) {
                        world.bossDefeated = true;
                        gainedXp = 50;
                        pushWorldEvent(world, "Guardiao da Maldicao derrotado!");
                    } else if (e.type == EnemyType::ShadowWatcher) {
                        gainedXp = 12;
                        world.questGuardsDefeated++;
                        pushWorldEvent(world, "Vigia Sombrio derrotado (+12 XP)");
                    } else {
                        world.questGuardsDefeated++;
                        pushWorldEvent(world, "Sentinela derrotado (+15 XP)");
                    }

                    if (!world.heroDead && hero.hp > 0) {
                        hero.xp += gainedXp;
                        if (!world.questGuardsRewardClaimed &&
                            world.questGuardsTotal > 0 &&
                            world.questGuardsDefeated >= world.questGuardsTotal) {
                            world.questGuardsRewardClaimed = true;
                            hero.xp += 20;
                            pushWorldEvent(world, "Missao da Taverna concluida! (+20 XP)");
                        }

                        const int targetLevel = (hero.xp >= 60) ? 3 : ((hero.xp >= 30) ? 2 : 1);
                        while (hero.level < targetLevel) {
                            hero.level++;
                            hero.bonusDamage += 3;
                            hero.maxHp += 10;
                            hero.hp = std::min(hero.maxHp, hero.hp + 10);
                            pushWorldEvent(world, "Heroi subiu para Nivel " + std::to_string(hero.level) + "!");
                        }
                    }
                }
                break;
            }
        }
    }
}

void Combat::resolveSanctuaryHeal(WorldState& world, const TileMap& map) {
    Hero& hero = world.hero;
    if (hero.hp <= 0 || hero.state != HeroState::Resting) {
        hero.healAccumulatorTicks = 0;
        return;
    }
    if (!map.isSanctuary(worldToTile(hero.pos))) {
        hero.healAccumulatorTicks = 0;
        return;
    }

    // 15 HP/s a 30 Hz = 1 HP a cada 2 ticks
    hero.healAccumulatorTicks++;
    if (hero.healAccumulatorTicks >= 2) {
        hero.healAccumulatorTicks = 0;
        if (hero.hp < hero.maxHp) {
            hero.hp = std::min(hero.maxHp, hero.hp + 1);
        }
    }
}

} // namespace chronos
