#pragma once

#include "entities/Types.hpp"
#include "world/TileMap.hpp"

#include <vector>

namespace chronos {

class Navigation {
public:
    // BFS em grid 4-direções. Retorna lista de tiles do início (excluído) até o destino (incluído).
    // Retorna vetor vazio se destino == início ou se não houver caminho.
    static std::vector<TileCoord> findPath(const TileMap& map, TileCoord start, TileCoord goal,
                                           bool avoidTraps = false,
                                           const std::vector<TileCoord>& blockedTiles = {});

    // Verifica se existe caminho transitável entre start e goal.
    static bool hasPath(const TileMap& map, TileCoord start, TileCoord goal);

    // Move pos em direção a targetPos com velocidade speedTilesPerSec e dt, respeitando paredes e limites do mapa.
    static Vec2 moveTowards(const TileMap& map, Vec2 pos, Vec2 targetPos, float speedTilesPerSec, float dt);
};

} // namespace chronos
