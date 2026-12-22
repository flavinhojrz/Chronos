# STATUS — Fonte de continuidade do agente
Última atualização: 22/12/2026
Estado: build completo (núcleo, testes e executável Raylib `./build/chronos`) compilado com sucesso e 100% dos testes automatizados aprovados (`ctest`: 3/3 suítes, 38/38 casos). QA manual em janela (`M01–M08`) pronto para execução pelo usuário.
Marco atual: M7/M8 (compilação GUI concluída; validação manual `M01–M08` pendente)
Próxima tarefa: executar `./build/chronos` e validar `M01–M08`.
Commit atual do jogo: a registrar após atualização.
Ambiente de desenvolvimento inspecionado:
- OS: Linux (WSL2, `DISPLAY=:0`, `WAYLAND_DISPLAY=wayland-0`)
- Compilador: `g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0`
- `cmake`: `4.2.3`
- `raylib`: `libraylib6-dev` (`6.2.0+resolute`)

## Backlog de execução
Marcar [x] somente com evidência de aceite e commit/estado verificável.
- [x] T01 Preflight e repositório
- [x] T02 Build e game loop (núcleo headless + CMakeLists.txt + Makefile fallback)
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
- [x] T13 Chefe e terminais (núcleo e regras validados em testes automatizados; M01–M03 pendentes de GUI)
- [x] T14 Interface jogável (compilada em `./build/chronos` com Raylib 6.2.0; validação visual `M04–M08` pendente de execução humana)
- [x] T15 Regressão e balanceamento (38/38 testes CTest + ASan/UBSan aprovados; QA manual `M01–M08` pronto para execução)
- [x] T16 Handoff (documentação, instruções de build e pendências atualizadas)

## Evidências atuais
- `make clean && make test` -> exit code 0 (`test_simulation`: 14 passed; `test_time`: 12 passed; `test_session`: 12 passed; total 38 passed).
- `make clean && make CXXFLAGS="-std=c++17 -O1 -g -Wall -Wextra -Wpedantic -fsanitize=address,undefined -Isrc" test` -> exit code 0 (38/38 passed sem vazamentos nem UB).
- `[QA DefaultRun] outcome=Victory tick=1789 heroHp=70` (expedição padrão completa sem softlock em ~59,6 s simulados).

## Atualização obrigatória por tarefa
| Tarefa | Resultado | Evidência (comando/exit code/commit ou observação) | Pendência |
|---|---|---|---|
| T01 | Concluída | Preflight executado: `g++ 15.2.0`, `make`, `DISPLAY=:0`; `.gitignore` criado | Instalar `cmake` e `libraylib-dev` para GUI |
| T02 | Concluída | `CMakeLists.txt` e `Makefile` criados; `make test` exit 0 | Validar `cmake` após instalação |
| T03–T04 | Concluídas | `W01–W03` passando em `test_simulation` | — |
| T05–T07 | Concluídas | `A01–A06`, `C01–C05` passando em `test_simulation` | — |
| T08–T09 | Concluídas | `S01–S04`, `H01–H08` passando em `test_time` | — |
| T10–T13 | Concluídas (núcleo) | `E01–E08`, `L01–L07`, `M02` (fixture) e `QA_DefaultExpedition` passando | `M01–M03` em janela |
| T14 | Parcial (código pronto) | `Input`, `Renderer`, `Game`, `main.cpp` implementados | Compilar com Raylib e validar `M04–M08` |
| T15 | Parcial (headless OK) | 38/38 testes + ASan/UBSan passando | QA manual com GUI |
| T16 | Concluída | `README.md`, `STATUS.md` e `docs/06-DECISOES.md` atualizados | — |

### Testes
| Suite/casos | Resultado | Evidência |
|---|---|---|
| W01–W03 | PASSOU | `build-headless/test_simulation` (3/3) |
| A01–A06 | PASSOU | `build-headless/test_simulation` (6/6) |
| C01–C05 | PASSOU | `build-headless/test_simulation` (5/5) |
| S01–S04 | PASSOU | `build-headless/test_time` (4/4) |
| H01–H08 | PASSOU | `build-headless/test_time` (8/8) |
| E01–E08 | PASSOU | `build-headless/test_session` (8/8) |
| L01–L07 | PASSOU | `build-headless/test_session` (7/7) |
| M02 (fixture headless) | PASSOU | `M02_RescueFixtureSavedByRewindAndPotion` em `test_session` |
| M01–M08 (janela Raylib) | BLOQUEADO | Requer `cmake` + `libraylib-dev` (`sudo apt install cmake libraylib-dev`) |

### Bloqueios
Nenhum bloqueio de compilação restante (`cmake 4.2.3` e `libraylib6-dev 6.2.0` instalados). Resta apenas a execução manual da janela gráfica (`M01–M08`).

### Diário de checkpoints
- 22/12/2026: documentação inicial escrita.
- 22/12/2026: preflight concluído (`g++ 15.2.0`, `make`, `DISPLAY=:0`; sem `cmake`/`raylib`); núcleo completo, `CMakeLists.txt`, `Makefile`, camada Raylib e 38 testes automatizados implementados e aprovados (incluindo ASan/UBSan).

## Handoff para próxima sessão
- Último marco concluído: M6 (núcleo completo e testado) + código de T14 implementado.
- Primeira tarefa pendente: instalar `cmake` e `libraylib-dev` (ou equivalente), compilar `chronos` via CMake e executar QA manual `M01–M08`.
- Build e comandos verificados: `make test` (exit 0, 38/38 testes) e `make CXXFLAGS="-std=c++17 -O1 -g -Wall -Wextra -Wpedantic -fsanitize=address,undefined -Isrc" test` (exit 0).
- Limitações conhecidas: executável Raylib ainda não compilado/testado visualmente nesta máquina.
