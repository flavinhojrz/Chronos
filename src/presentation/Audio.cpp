#include "presentation/Audio.hpp"

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <vector>

namespace chronos {

namespace {

Sound makeTone(float startFreq, float endFreq, float durationSec, float amp, bool squareWave) {
    constexpr int kSampleRate = 22050;
    const int frameCount = static_cast<int>(durationSec * static_cast<float>(kSampleRate));
    auto* samples = static_cast<short*>(std::malloc(static_cast<std::size_t>(frameCount) * sizeof(short)));
    if (!samples) {
        return Sound{};
    }

    double phase = 0.0;
    for (int i = 0; i < frameCount; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(frameCount);
        const float freq = startFreq + (endFreq - startFreq) * t;
        const float env = (1.0f - t) * (1.0f - t);
        phase += 2.0 * 3.14159265358979323846 * static_cast<double>(freq) / static_cast<double>(kSampleRate);
        float s = static_cast<float>(std::sin(phase));
        if (squareWave) {
            s = (s >= 0.0f) ? 1.0f : -1.0f;
        }
        const float val = s * env * amp * 32767.0f;
        samples[i] = static_cast<short>(val);
    }

    Wave wave{};
    wave.frameCount = static_cast<unsigned int>(frameCount);
    wave.sampleRate = static_cast<unsigned int>(kSampleRate);
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = samples;

    Sound snd = LoadSoundFromWave(wave);
    UnloadWave(wave); // Libera samples
    return snd;
}

Sound makeAmbientLoop() {
    constexpr int kSampleRate = 22050;
    constexpr float kDurationSec = 4.0f;
    const int frameCount = static_cast<int>(kDurationSec * static_cast<float>(kSampleRate));
    auto* samples = static_cast<short*>(std::malloc(static_cast<std::size_t>(frameCount) * sizeof(short)));
    if (!samples) {
        return Sound{};
    }

    // Progressão suave pentatônica em Ré menor (D3, F3, A3, C4)
    constexpr float kNotes[4] = {146.83f, 174.61f, 220.00f, 261.63f};
    double p0 = 0.0;
    double p1 = 0.0;
    for (int i = 0; i < frameCount; ++i) {
        const float sec = static_cast<float>(i) / static_cast<float>(kSampleRate);
        const int beat = static_cast<int>(sec) % 4;
        const float localT = sec - static_cast<float>(static_cast<int>(sec));
        const float env = std::sin(3.14159265f * localT); // Fade suave em cada nota (sem estalo no loop)

        p0 += 2.0 * 3.14159265358979323846 * static_cast<double>(kNotes[beat]) / static_cast<double>(kSampleRate);
        p1 += 2.0 * 3.14159265358979323846 * static_cast<double>(73.42f) / static_cast<double>(kSampleRate); // Drone D2
        const float val = (0.55f * static_cast<float>(std::sin(p0)) * env +
                           0.45f * static_cast<float>(std::sin(p1))) * 0.08f * 32767.0f;
        samples[i] = static_cast<short>(val);
    }

    Wave wave{};
    wave.frameCount = static_cast<unsigned int>(frameCount);
    wave.sampleRate = static_cast<unsigned int>(kSampleRate);
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = samples;

    Sound snd = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return snd;
}

} // namespace

void Audio::init() {
    InitAudioDevice();
    ready_ = IsAudioDeviceReady();
    if (!ready_) {
        return;
    }

    sfxAttack_ = makeTone(520.0f, 240.0f, 0.09f, 0.25f, true);
    sfxHit_ = makeTone(190.0f, 80.0f, 0.12f, 0.30f, true);
    sfxHeal_ = makeTone(440.0f, 880.0f, 0.18f, 0.22f, false);
    sfxPause_ = makeTone(330.0f, 260.0f, 0.08f, 0.18f, false);
    sfxRewind_ = makeTone(760.0f, 220.0f, 0.26f, 0.28f, false);
    sfxVictory_ = makeTone(523.25f, 1046.5f, 0.38f, 0.28f, false);
    sfxDefeat_ = makeTone(240.0f, 95.0f, 0.42f, 0.28f, true);
    bgmLoop_ = makeAmbientLoop();
    setVolumeLevel(volumeLevel_);
}

void Audio::shutdown() {
    if (!ready_) {
        return;
    }
    StopSound(bgmLoop_);
    UnloadSound(bgmLoop_);
    UnloadSound(sfxAttack_);
    UnloadSound(sfxHit_);
    UnloadSound(sfxHeal_);
    UnloadSound(sfxPause_);
    UnloadSound(sfxRewind_);
    UnloadSound(sfxVictory_);
    UnloadSound(sfxDefeat_);
    CloseAudioDevice();
    ready_ = false;
}

void Audio::setVolumeLevel(int level) {
    volumeLevel_ = level % 3;
    if (!ready_) {
        return;
    }
    const float vol = (volumeLevel_ == 0) ? 0.0f : (volumeLevel_ == 1 ? 0.45f : 1.0f);
    SetMasterVolume(vol);
    if (volumeLevel_ == 0 && IsSoundPlaying(bgmLoop_)) {
        StopSound(bgmLoop_);
    }
}

void Audio::updateMusic() {
    if (!ready_ || volumeLevel_ == 0) {
        return;
    }
    if (!IsSoundPlaying(bgmLoop_)) {
        PlaySound(bgmLoop_);
    }
}

void Audio::playAttack() {
    if (ready_ && volumeLevel_ > 0) PlaySound(sfxAttack_);
}
void Audio::playHit() {
    if (ready_ && volumeLevel_ > 0) PlaySound(sfxHit_);
}
void Audio::playHeal() {
    if (ready_ && volumeLevel_ > 0) PlaySound(sfxHeal_);
}
void Audio::playPause() {
    if (ready_ && volumeLevel_ > 0) PlaySound(sfxPause_);
}
void Audio::playRewind() {
    if (ready_ && volumeLevel_ > 0) PlaySound(sfxRewind_);
}
void Audio::playVictory() {
    if (ready_ && volumeLevel_ > 0) PlaySound(sfxVictory_);
}
void Audio::playDefeat() {
    if (ready_ && volumeLevel_ > 0) PlaySound(sfxDefeat_);
}

} // namespace chronos
