#pragma once

#include "core/Profile.hpp"
#include "core/Session.hpp"
#include "presentation/Audio.hpp"
#include "presentation/Input.hpp"

namespace chronos {

class Game {
public:
    void run();

private:
    Session session_;
    Audio audio_;
    PresentationSettings settings_;
    ProfileData profile_;
};

} // namespace chronos
