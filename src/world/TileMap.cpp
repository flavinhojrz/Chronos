#include "world/TileMap.hpp"

#include <cstddef>

namespace chronos {

TileMap::TileMap(int width, int height)
    : width_(width),
      height_(height),
      tiles_(static_cast<std::size_t>(width * height), TileType::Wall) {}

bool TileMap::inBounds(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

TileType TileMap::at(int x, int y) const {
    if (!inBounds(x, y)) {
        return TileType::Wall;
    }
    return tiles_[static_cast<std::size_t>(y * width_ + x)];
}

void TileMap::set(int x, int y, TileType type) {
    if (!inBounds(x, y)) {
        return;
    }
    tiles_[static_cast<std::size_t>(y * width_ + x)] = type;
}

bool TileMap::isWalkable(int x, int y) const {
    return inBounds(x, y) && at(x, y) != TileType::Wall;
}

bool TileMap::isWalkablePos(Vec2 p) const {
    if (p.x < 0.0f || p.y < 0.0f) {
        return false;
    }
    return isWalkable(worldToTile(p));
}

bool TileMap::isSanctuary(TileCoord t) const {
    const TileType tt = at(t);
    return tt == TileType::Sanctuary || tt == TileType::Spawn || tt == TileType::Tavern;
}

} // namespace chronos
