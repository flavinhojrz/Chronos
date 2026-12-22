#pragma once

#include "core/Config.hpp"
#include "entities/Types.hpp"

namespace chronos {

enum class ItemType {
    Potion,
    StasisSeal
};

enum class ItemOrigin {
    Native,
    Temporal
};

struct Item {
    EntityId id = 0;
    ItemType type = ItemType::Potion;
    ItemOrigin origin = ItemOrigin::Native;
    TileCoord tile{};
    Vec2 pos{};
    int healAmount = Config::kPotionHealAmount;
    bool consumed = false;
};

} // namespace chronos
