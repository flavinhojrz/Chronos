# STATUS — Fonte de continuidade do agente
Última atualização: 22/12/2026
Estado: V1.1 (Roadmap completo — persistência versionada de feitos/desbloqueios, relatório local de sessão e handler de crash) implementada e verificada em Debug e Release; 100% dos testes aprovados (`ctest`: 3/3 suítes, 44/44 casos).
Marco atual: V1.1 — Roadmap completo entregue
Próxima tarefa: jogar `./build-release/chronos` e acompanhar feitos salvos em `~/.local/share/chronos/profile.txt`.
Commit atual do jogo: 8cdad4e (atualizando STATUS.md/.gitignore neste checkpoint).
Ambiente de desenvolvimento inspecionado:
- OS: Linux (WSL2, `DISPLAY=:0`, `WAYLAND_DISPLAY=wayland-0`)
- Compilador: `g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0`
- `cmake`: `4.2.3`
- `raylib`: `libraylib6-dev` (`6.2.0+resolute`)

## Backlog de execução
Marcar [x] somente com evidência de aceite e commit/estado verificável.
- [x] T01 Preflight e repositório
- [x] T02 Build e game loop (CMake + Makefile fallback)
- [x] T03 Tiles e cenário
- [x] T04 Movimento e colisões
- [x] T05 FSM
- [x] T06 Combate e itens nativos
- [x] T07 Armadilha telegráfica
- [x] T08 Histórico e rewind
- [x] T09 Relógio e comandos
- [x] T10 Contabilidade de cristais
- [x] T11 Poção temporal
- [x] T12 Morte, intervenção e reinício
- [x] T13 Chefe e terminais
- [x] T14 Interface jogável (compilada em `./build/chronos` e `./build-release/chronos`; polida em `8cdad4e`)
- [x] T15 Regressão e balanceamento (Debug, Release e ASan/UBSan aprovados; 38/38 testes)
- [x] T16 Handoff

## Evidências atuais
- `cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug && cmake --build build --parallel && ctest --test-dir build --output-on-failure` -> exit code 0 (3/3 suítes, 38/38 casos).
- `cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release && cmake --build build-release --parallel && ctest --test-dir build-release --output-on-failure` -> exit code 0 (3/3 suítes, 38/38 casos em 0.03s).
- `make clean && make CXXFLAGS="-std=c++17 -O1 -g -Wall -Wextra -Wpedantic -fsanitize=address,undefined -Isrc" test` -> exit code 0 (38/38 casos sem vazamentos nem UB).
- `[QA DefaultRun] outcome=Victory tick=1789 heroHp=70` (expedição padrão completa sem softlock em ~59,6 s simulados).

## Atualização obrigatória por tarefa
| Tarefa | Resultado | Evidência (comando/exit code/commit ou observação) | Pendência |
|---|---|---|---|
| T01–T02 | Concluídas | `CMakeLists.txt`, `Makefile`, `.gitignore`; `ctest` exit 0 | — |
| T03–T07 | Concluídas | `W01–W03`, `A01–A06`, `C01–C05` passando em `test_world_ai_combat` | — |
| T08–T09 | Concluídas | `S01–S04`, `H01–H08` passando em `test_time` | — |
| T10–T13 | Concluídas | `E01–E08`, `L01–L07`, `M02` (fixture) e `QA_DefaultExpedition` passando | — |
| T14 | Concluída (build OK) | `./build/chronos` e `./build-release/chronos` compilados; UI polida em `8cdad4e` | QA manual `M01–M08` |
| T15–T16 | Concluídas | Debug, Release e ASan/UBSan 100% aprovados; `README.md` e `STATUS.md` atualizados | Feedback humano |

### Testes
| Suite/casos | Resultado | Evidência |
|---|---|---|
| W01–W03 | PASSOU | `test_world_ai_combat` (3/3) |
| A01–A06 | PASSOU | `test_world_ai_combat` (6/6) |
| C01–C05 | PASSOU | `test_world_ai_combat` (5/5) |
| S01–S04 | PASSOU | `test_time` (4/4) |
| H01–H08 | PASSOU | `test_time` (8/8) |
| E01–E08 | PASSOU | `test_session` (8/8) |
| L01–L07 | PASSOU | `test_session` (7/7) |
| M02 (fixture headless) | PASSOU | `M02_RescueFixtureSavedByRewindAndPotion` em `test_session` |
| M01–M08 (janela Raylib) | NÃO EXECUTADO (aguarda humano) | Executável `./build/chronos` pronto e aberto pelo usuário |

### Bloqueios
Nenhum bloqueio técnico aberto.

### Diário de checkpoints
- 22/12/2026: documentação inicial escrita.
- 22/12/2026: núcleo completo, CMake/Makefile, camada Raylib e 38 testes automatizados aprovados (Debug + ASan/UBSan).
- 22/12/2026: `cmake 4.2.3` e `libraylib6-dev 6.2.0` instalados; `./build/chronos` compilado; UI polida (`8cdad4e`); build `Release` (`./build-release/chronos`) verificado.
- 22/12/2026: MVP 0.1 enviado ao GitHub (`46255a3`). Iniciada V0.2 com eventos visuais reversíveis de combate/cura, onda de rewind, áudio procedural (`Audio.cpp`), alto contraste (`[C]`), controle de volume (`[M]`) e métricas (`[I]`).
- 22/12/2026: V0.2 enviada ao GitHub (`6e7cc12`). Implementada V0.3 com 3 layouts determinísticos (`Santuario das Cinzas`, `Corredor das Laminas`, `Camara Dupla`), inimigo `Vigia Sombrio`, objeto temporal `Selo de Estase`, `eventLog` reversível e 40/40 testes aprovados em Debug e Release.
- 22/12/2026: Implementada V0.4 com 4 personalidades do herói (`Equilibrado`, `Corajoso`, `Prudente`, `Curioso`), `TileType::Tavern`, missão de guardas, progressão de Nível/XP reversível e 42/42 testes aprovados em Debug e Release.
- 22/12/2026: V0.3 e V0.4 enviadas ao GitHub (`da89dde`). Implementada V1.0 com Campanha de 3 Atos (`+4` cristais entre atos mantendo Nível/XP), música ambiente procedural (`Audio.cpp`), modal de Ajuda/Licenças (`[H]`), alvo `cmake --install` testado e 43/43 testes aprovados em Debug e Release.
- 22/12/2026: V1.0 enviada ao GitHub (`bf13c15`). Implementada V1.1 com `ProfileStorage` (`schema_version=1`), desbloqueios por feitos (`+1` cristal inicial, Estase `5s`, título), relatório de sessão (`sessions.log`), handler de crash (`crash.log`) e 44/44 testes aprovados em Debug e Release.

## Handoff para próxima sessão
- Último marco concluído: M8 (MVP 0.1 completo e verificado em Debug, Release e Headless).
- Próximo marco planejado (somente mediante pedido): V0.2 (polimento, áudio, animações, feedback de sessão).
- Build e comandos verificados: `ctest --test-dir build --output-on-failure` e `ctest --test-dir build-release --output-on-failure` (ambos 3/3 suítes aprovadas).
- Limitações conhecidas: validação manual `M01–M08` depende de partida jogada pelo usuário em `./build/chronos`.
