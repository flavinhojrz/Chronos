#pragma once

#include "raylib.h"

namespace chronos {

class Audio {
public:
    void init();
    void shutdown();

    void setVolumeLevel(int level); // 0=Mudo, 1=50%, 2=100%
    int volumeLevel() const { return volumeLevel_; }
    void updateMusic();

    void playAttack();
    void playHit();
    void playHeal();
    void playPause();
    void playRewind();
    void playVictory();
    void playDefeat();

private:
    bool ready_ = false;
    int volumeLevel_ = 2;
    Sound sfxAttack_{};
    Sound sfxHit_{};
    Sound sfxHeal_{};
    Sound sfxPause_{};
    Sound sfxRewind_{};
    Sound sfxVictory_{};
    Sound sfxDefeat_{};
    Sound bgmLoop_{};
};

} // namespace chronos
