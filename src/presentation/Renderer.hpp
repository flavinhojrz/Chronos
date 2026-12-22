#pragma once

#include "core/Session.hpp"
#include "entities/Types.hpp"
#include "presentation/Input.hpp"

namespace chronos {

class Renderer {
public:
    static void draw(const Session& session,
                     const PresentationSettings& settings,
                     TileCoord hoveredTile,
                     bool hasHoverTile);
};

} // namespace chronos
