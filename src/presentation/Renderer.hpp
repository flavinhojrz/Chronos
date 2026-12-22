#pragma once

#include "core/Session.hpp"
#include "entities/Types.hpp"

namespace chronos {

class Renderer {
public:
    static void draw(const Session& session, TileCoord hoveredTile, bool hasHoverTile);
};

} // namespace chronos
