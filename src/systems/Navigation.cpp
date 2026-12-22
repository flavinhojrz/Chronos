#include "systems/Navigation.hpp"

#include <algorithm>
#include <array>
#include <queue>

namespace chronos {

std::vector<TileCoord> Navigation::findPath(const TileMap& map, TileCoord start, TileCoord goal,
                                            bool avoidTraps,
                                            const std::vector<TileCoord>& blockedTiles) {
    if (!map.inBounds(start) || !map.inBounds(goal)) {
        return {};
    }
    if (!map.isWalkable(start) || !map.isWalkable(goal)) {
        return {};
    }
    if (start == goal) {
        return {};
    }

    const int w = map.width();
    const int h = map.height();
    const int total = w * h;

    auto idx = [w](TileCoord t) { return t.y * w + t.x; };

    std::vector<bool> blocked(static_cast<std::size_t>(total), false);
    for (const TileCoord& bt : blockedTiles) {
        if (map.inBounds(bt) && bt != start && bt != goal) {
            blocked[static_cast<std::size_t>(idx(bt))] = true;
        }
    }

    std::vector<int> parent(static_cast<std::size_t>(total), -1);
    std::vector<bool> visited(static_cast<std::size_t>(total), false);

    std::queue<TileCoord> q;
    const int startIdx = idx(start);
    visited[static_cast<std::size_t>(startIdx)] = true;
    q.push(start);

    // Ordem determinística: direita, esquerda, baixo, cima
    constexpr std::array<TileCoord, 4> dirs = {
        TileCoord{1, 0}, TileCoord{-1, 0}, TileCoord{0, 1}, TileCoord{0, -1}
    };

    bool found = false;
    while (!q.empty()) {
        const TileCoord cur = q.front();
        q.pop();

        if (cur == goal) {
            found = true;
            break;
        }

        for (const TileCoord& d : dirs) {
            const TileCoord next{cur.x + d.x, cur.y + d.y};
            if (!map.isWalkable(next)) {
                continue;
            }
            const int nIdx = idx(next);
            if (visited[static_cast<std::size_t>(nIdx)] || blocked[static_cast<std::size_t>(nIdx)]) {
                continue;
            }
            if (avoidTraps && next != goal && map.at(next) == TileType::TrapFloor) {
                continue;
            }
            visited[static_cast<std::size_t>(nIdx)] = true;
            parent[static_cast<std::size_t>(nIdx)] = idx(cur);
            q.push(next);
        }
    }

    if (!found) {
        return {};
    }

    std::vector<TileCoord> path;
    int curIdx = idx(goal);
    while (curIdx != startIdx && curIdx != -1) {
        path.push_back(TileCoord{curIdx % w, curIdx / w});
        curIdx = parent[static_cast<std::size_t>(curIdx)];
    }
    std::reverse(path.begin(), path.end());
    return path;
}

bool Navigation::hasPath(const TileMap& map, TileCoord start, TileCoord goal) {
    if (!map.isWalkable(start) || !map.isWalkable(goal)) {
        return false;
    }
    if (start == goal) {
        return true;
    }
    return !findPath(map, start, goal).empty();
}

Vec2 Navigation::moveTowards(const TileMap& map, Vec2 pos, Vec2 targetPos, float speedTilesPerSec, float dt) {
    const float dx = targetPos.x - pos.x;
    const float dy = targetPos.y - pos.y;
    const float dist = std::sqrt(dx * dx + dy * dy);
    if (dist < 1e-5f) {
        return pos;
    }

    const float maxStep = speedTilesPerSec * dt;
    const float step = std::min(dist, maxStep);
    const float nx = (dx / dist) * step;
    const float ny = (dy / dist) * step;

    Vec2 next = pos;
    // Tenta movimento combinado; se bater em parede, desliza por eixo
    const Vec2 candidate{pos.x + nx, pos.y + ny};
    if (map.isWalkablePos(candidate)) {
        next = candidate;
    } else {
        const Vec2 candX{pos.x + nx, pos.y};
        if (map.isWalkablePos(candX)) {
            next.x = candX.x;
        }
        const Vec2 candY{next.x, pos.y + ny};
        if (map.isWalkablePos(candY)) {
            next.y = candY.y;
        }
    }

    // Clamp estrito aos limites do mapa
    const float maxX = static_cast<float>(map.width()) - 0.001f;
    const float maxY = static_cast<float>(map.height()) - 0.001f;
    next.x = std::clamp(next.x, 0.001f, maxX);
    next.y = std::clamp(next.y, 0.001f, maxY);
    if (!map.isWalkablePos(next)) {
        return pos;
    }
    return next;
}

} // namespace chronos
