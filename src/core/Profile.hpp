#pragma once

#include <string>

namespace chronos {

struct ProfileData {
    static constexpr int kCurrentSchemaVersion = 1;

    int schemaVersion = kCurrentSchemaVersion;
    int runsPlayed = 0;
    int victories = 0;
    int campaignVictories = 0;
    int bestCrystals = 0;

    // Desbloqueios sem farm infinito (baseados em feitos)
    bool unlockedBonusCrystal = false;   // +1 cristal inicial ao vencer 1 partida
    bool unlockedExtendedStasis = false; // +1s no Selo de Estase ao vencer usando Selo
    bool unlockedEternalTitle = false;   // Título "Guardiao Eterno" ao vencer Campanha
};

class ProfileStorage {
public:
    static std::string defaultDirectory();
    static std::string defaultProfilePath();
    static std::string defaultSessionLogPath();

    static ProfileData load(const std::string& path);
    static bool save(const std::string& path, const ProfileData& data);
    static void appendSessionLog(const std::string& path, const std::string& line);
};

} // namespace chronos
