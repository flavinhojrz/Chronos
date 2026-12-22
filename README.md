# Chronos — Ecos do Tempo
Versão 0.1 (MVP) • C++17 + Raylib + CMake

Chronos é um RPG 2D top-down no qual o jogador é o guardião do tempo, não o herói. O herói explora, combate, recua e descansa autonomamente; o jogador observa e intervém consumindo cristais finitos para pausar, acelerar, retroceder no tempo ou posicionar uma poção temporal.

## Controles (MVP)
- `Enter`: iniciar expedição / aceitar novo ciclo na tela de morte / jogar novamente após vitória ou derrota
- `G` (na tela inicial): alternar entre **Mapa Único** e **Campanha (3 Atos)**
- `← / →` (na tela inicial): escolher entre os 3 layouts de expedição
- `↑ / ↓` (na tela inicial): escolher a personalidade do herói (`Equilibrado`, `Corajoso`, `Prudente`, `Curioso`)
- `H`: abrir/fechar tela de **Ajuda e Licenças**
- `Espaço`: pausar (`-1` cristal) ou retomar (`0` cristais)
- `F`: alternar velocidade normal / `2x` (`-1` cristal ao ativar, `0` ao desativar)
- `R`: rewind de até 10 s (`-3` cristais; exige ao menos 1 s de histórico)
- `Tab` (durante a pausa): alternar objeto temporal entre **Poção Temporal** (`+30 HP`, `-2 cr`) e **Selo de Estase** (paralisa inimigos por `4 s`, `-2 cr`)
- `Clique esquerdo`: colocar objeto temporal selecionado em tile válido durante a pausa ou acionar botões do HUD
- `N`: iniciar nova expedição explícita
- `M`: alternar volume (`100%` / `50%` / `Mudo`)
- `C`: alternar modo de alto contraste
- `I`: mostrar/ocultar métricas de diagnóstico (`FPS`, `Tick`, memória do histórico)

## Build e testes

### 1. Núcleo e testes headless (sem Raylib nem CMake)
Verificado neste ambiente com `g++ 15.2.0` e `make`:
```sh
make test
```
Executa 38 testes determinísticos (`test_simulation`, `test_time`, `test_session`).

### 2. Build completo com CMake + Raylib (GUI)
Requer `cmake` (>= 3.16) e `raylib` (ex.: `libraylib6-dev` no Ubuntu 26.04 / `libraylib-dev`):
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/chronos
```

Build headless via CMake:
```sh
cmake -S . -B build-headless -DCHRONOS_BUILD_GAME=OFF -DBUILD_TESTING=ON
cmake --build build-headless --parallel
ctest --test-dir build-headless --output-on-failure
```

## Estrutura do projeto
- `src/core/`: `Config.hpp`, `WorldState.hpp`, `Simulation.hpp/.cpp`, `Session.hpp/.cpp`
- `src/entities/`: `Types.hpp`, `Hero.hpp`, `Enemy.hpp`, `Item.hpp`, `Trap.hpp`
- `src/systems/`: `Navigation.hpp/.cpp`, `HeroAI.hpp/.cpp`, `Combat.hpp/.cpp`, `TimeHistory.hpp/.cpp`
- `src/world/`: `TileMap.hpp/.cpp`, `Scenario.hpp/.cpp`
- `src/presentation/`: `Input.hpp/.cpp`, `Renderer.hpp/.cpp`, `Game.hpp/.cpp` e `src/main.cpp`
- `tests/`: `test_simulation.cpp`, `test_time.cpp`, `test_session.cpp`
- `docs/`: GDD, arquitetura, roadmap, plano de ação, plano de testes e decisões.
- `STATUS.md`: estado atual da execução e evidências verificadas.
