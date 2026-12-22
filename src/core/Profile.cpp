#include "core/Profile.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace chronos {

std::string ProfileStorage::defaultDirectory() {
    const char* home = std::getenv("HOME");
    if (home && home[0] != '\0') {
        return std::string(home) + "/.local/share/chronos";
    }
    return ".";
}

std::string ProfileStorage::defaultProfilePath() {
    return defaultDirectory() + "/profile.txt";
}

std::string ProfileStorage::defaultSessionLogPath() {
    return defaultDirectory() + "/sessions.log";
}

ProfileData ProfileStorage::load(const std::string& path) {
    ProfileData data;
    std::ifstream in(path);
    if (!in.is_open()) {
        return data;
    }

    int version = 0;
    std::string line;
    while (std::getline(in, line)) {
        const auto eq = line.find('=');
        if (eq == std::string::npos) {
            continue;
        }
        const std::string key = line.substr(0, eq);
        const std::string val = line.substr(eq + 1);
        try {
            const int num = std::stoi(val);
            if (key == "schema_version") {
                version = num;
            } else if (key == "runs_played") {
                data.runsPlayed = num;
            } else if (key == "victories") {
                data.victories = num;
            } else if (key == "campaign_victories") {
                data.campaignVictories = num;
            } else if (key == "best_crystals") {
                data.bestCrystals = num;
            } else if (key == "unlock_bonus_crystal") {
                data.unlockedBonusCrystal = (num != 0);
            } else if (key == "unlock_extended_stasis") {
                data.unlockedExtendedStasis = (num != 0);
            } else if (key == "unlock_eternal_title") {
                data.unlockedEternalTitle = (num != 0);
            }
        } catch (...) {
            // Ignora linhas malformadas preservando defaults seguros
        }
    }

    if (version != ProfileData::kCurrentSchemaVersion) {
        return ProfileData{};
    }
    data.schemaVersion = version;
    return data;
}

bool ProfileStorage::save(const std::string& path, const ProfileData& data) {
    std::error_code ec;
    const std::filesystem::path fsPath(path);
    if (fsPath.has_parent_path()) {
        std::filesystem::create_directories(fsPath.parent_path(), ec);
    }

    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out << "schema_version=" << ProfileData::kCurrentSchemaVersion << "\n"
        << "runs_played=" << data.runsPlayed << "\n"
        << "victories=" << data.victories << "\n"
        << "campaign_victories=" << data.campaignVictories << "\n"
        << "best_crystals=" << data.bestCrystals << "\n"
        << "unlock_bonus_crystal=" << (data.unlockedBonusCrystal ? 1 : 0) << "\n"
        << "unlock_extended_stasis=" << (data.unlockedExtendedStasis ? 1 : 0) << "\n"
        << "unlock_eternal_title=" << (data.unlockedEternalTitle ? 1 : 0) << "\n";
    return out.good();
}

void ProfileStorage::appendSessionLog(const std::string& path, const std::string& line) {
    std::error_code ec;
    const std::filesystem::path fsPath(path);
    if (fsPath.has_parent_path()) {
        std::filesystem::create_directories(fsPath.parent_path(), ec);
    }
    std::ofstream out(path, std::ios::app);
    if (out.is_open()) {
        out << line << "\n";
    }
}

} // namespace chronos
