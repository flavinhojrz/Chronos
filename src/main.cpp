#include "core/Profile.hpp"
#include "presentation/Game.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        chronos::Game game;
        game.run();
        return 0;
    } catch (const std::exception& ex) {
        const std::string msg = std::string("Fatal exception: ") + ex.what();
        chronos::ProfileStorage::appendSessionLog(chronos::ProfileStorage::defaultDirectory() + "/crash.log", msg);
        std::cerr << msg << "\n";
        return 1;
    } catch (...) {
        const std::string msg = "Fatal unknown exception";
        chronos::ProfileStorage::appendSessionLog(chronos::ProfileStorage::defaultDirectory() + "/crash.log", msg);
        std::cerr << msg << "\n";
        return 1;
    }
}
