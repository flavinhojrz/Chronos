#pragma once

#include "core/Session.hpp"

namespace chronos {

class Game {
public:
    void run();

private:
    Session session_;
};

} // namespace chronos
