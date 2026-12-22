#pragma once

#include "entities/Types.hpp"

#include <vector>

namespace chronos {

enum class TileType {
    Wall,
    Floor,
    Sanctuary,
    Tavern,
    TrapFloor,
    Spawn,
    BossGoal
};

class TileMap {
public:
    TileMap() = default;
    TileMap(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    bool inBounds(int x, int y) const;
    bool inBounds(TileCoord t) const { return inBounds(t.x, t.y); }

    TileType at(int x, int y) const;
    TileType at(TileCoord t) const { return at(t.x, t.y); }

    void set(int x, int y, TileType type);
    void set(TileCoord t, TileType type) { set(t.x, t.y, type); }

    bool isWalkable(int x, int y) const;
    bool isWalkable(TileCoord t) const { return isWalkable(t.x, t.y); }
    bool isWalkablePos(Vec2 p) const;

    bool isSanctuary(TileCoord t) const;

    TileCoord spawnTile() const { return spawnTile_; }
    TileCoord sanctuaryTile() const { return sanctuaryTile_; }
    TileCoord bossGoalTile() const { return bossGoalTile_; }

    void setSpawnTile(TileCoord t) { spawnTile_ = t; }
    void setSanctuaryTile(TileCoord t) { sanctuaryTile_ = t; }
    void setBossGoalTile(TileCoord t) { bossGoalTile_ = t; }

private:
    int width_ = 0;
    int height_ = 0;
    std::vector<TileType> tiles_;
    TileCoord spawnTile_{1, 1};
    TileCoord sanctuaryTile_{1, 1};
    TileCoord bossGoalTile_{1, 1};
};

} // namespace chronos
