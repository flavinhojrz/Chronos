#pragma once

#include <cmath>
#include <cstdint>

namespace chronos {

using Tick = std::uint64_t;
using EntityId = std::uint32_t;

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    bool operator==(const Vec2& other) const {
        return std::fabs(x - other.x) < 1e-4f && std::fabs(y - other.y) < 1e-4f;
    }
};

struct TileCoord {
    int x = 0;
    int y = 0;

    bool operator==(const TileCoord& other) const {
        return x == other.x && y == other.y;
    }
    bool operator!=(const TileCoord& other) const {
        return !(*this == other);
    }
};

inline Vec2 tileCenter(TileCoord t) {
    return Vec2{static_cast<float>(t.x) + 0.5f, static_cast<float>(t.y) + 0.5f};
}

inline TileCoord worldToTile(Vec2 p) {
    return TileCoord{static_cast<int>(std::floor(p.x)), static_cast<int>(std::floor(p.y))};
}

inline float distanceSq(Vec2 a, Vec2 b) {
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    return dx * dx + dy * dy;
}

inline float distance(Vec2 a, Vec2 b) {
    return std::sqrt(distanceSq(a, b));
}

} // namespace chronos
