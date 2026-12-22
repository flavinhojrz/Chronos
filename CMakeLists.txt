cmake_minimum_required(VERSION 3.16)
project(Chronos VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CHRONOS_BUILD_GAME "Build Raylib game executable" ON)
option(BUILD_TESTING "Build unit and integration tests" ON)

add_library(chronos_core STATIC
    src/world/TileMap.cpp
    src/world/Scenario.cpp
    src/systems/Navigation.cpp
    src/systems/HeroAI.cpp
    src/systems/Combat.cpp
    src/systems/TimeHistory.cpp
    src/core/Profile.cpp
    src/core/Simulation.cpp
    src/core/Session.cpp
)

target_include_directories(chronos_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(MSVC)
    target_compile_options(chronos_core PRIVATE /W4)
else()
    target_compile_options(chronos_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(CHRONOS_BUILD_GAME)
    find_package(raylib QUIET)
    if(NOT raylib_FOUND)
        find_package(PkgConfig QUIET)
        if(PkgConfig_FOUND)
            pkg_check_modules(RAYLIB QUIET raylib>=5.0)
        endif()
    endif()

    if(raylib_FOUND OR RAYLIB_FOUND)
        add_executable(chronos
            src/main.cpp
            src/presentation/Audio.cpp
            src/presentation/Input.cpp
            src/presentation/Renderer.cpp
            src/presentation/Game.cpp
        )
        target_link_libraries(chronos PRIVATE chronos_core)
        if(raylib_FOUND)
            target_link_libraries(chronos PRIVATE raylib)
        else()
            target_include_directories(chronos PRIVATE ${RAYLIB_INCLUDE_DIRS})
            target_link_libraries(chronos PRIVATE ${RAYLIB_LIBRARIES})
        endif()
        if(MSVC)
            target_compile_options(chronos PRIVATE /W4)
        else()
            target_compile_options(chronos PRIVATE -Wall -Wextra -Wpedantic)
        endif()
        install(TARGETS chronos RUNTIME DESTINATION bin)
    else()
        message(WARNING "Raylib >= 5.0 not found; skipping 'chronos' executable. Install raylib or pass -DCHRONOS_BUILD_GAME=OFF.")
    endif()
endif()

if(BUILD_TESTING)
    enable_testing()

    add_executable(test_world_ai_combat tests/test_simulation.cpp)
    target_link_libraries(test_world_ai_combat PRIVATE chronos_core)
    add_test(NAME WorldAICombatTests COMMAND test_world_ai_combat)

    add_executable(test_time tests/test_time.cpp)
    target_link_libraries(test_time PRIVATE chronos_core)
    add_test(NAME TimeTests COMMAND test_time)

    add_executable(test_session tests/test_session.cpp)
    target_link_libraries(test_session PRIVATE chronos_core)
    add_test(NAME SessionTests COMMAND test_session)
endif()
