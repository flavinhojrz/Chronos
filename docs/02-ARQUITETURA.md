# Arquitetura técnica — C++17
Documento normativo para o MVP. Nomes são propostas de classes e funções próprias, não APIs de biblioteca.

## 1. Escolhas e restrições
- C++17 com STL para núcleo e testes. Raylib para janela, desenho, teclado/mouse e, futuramente, áudio. CMake para build; CTest para registrar executáveis de teste.
- Verificar compilador, CMake, Git, Raylib e disponibilidade de display no ambiente real. Não presumir que WSLg está ativo. Fixar versão de Raylib após consulta às fontes oficiais, preferir configuração reproduzível; manter opção de compilar testes sem Raylib nem display.
- Dados de entidades em structs de valor; evitar ECS, física complexa, threads, scripting, serviços e frameworks desnecessários.
- O repositório deve compilar o núcleo sem dependência de janela. Código C++ para lógica, apresentação e testes; CMakeLists e Markdown não são código de gameplay.

## 2. Organização proposta
```
.
├── AGENTS.md
├── README.md
├── STATUS.md
├── docs/
├── CMakeLists.txt
├── .gitignore
├── assets/
├── src/
│   ├── main.cpp
│   ├── core/
│   │   ├── WorldState.hpp
│   │   ├── Simulation.hpp/.cpp
│   │   ├── Session.hpp/.cpp
│   │   └── Config.hpp
│   ├── entities/
│   │   ├── Hero.hpp
│   │   ├── Enemy.hpp
│   │   └── Item.hpp
│   ├── systems/
│   │   ├── HeroAI.hpp/.cpp
│   │   ├── Navigation.hpp/.cpp
│   │   ├── Combat.hpp/.cpp
│   │   └── TimeHistory.hpp/.cpp
│   ├── world/
│   │   ├── TileMap.hpp/.cpp
│   │   └── Scenario.hpp/.cpp
│   └── presentation/
│       ├── Game.hpp/.cpp
│       ├── Renderer.hpp/.cpp
│       └── Input.hpp/.cpp
└── tests/
    ├── test_simulation.cpp
    ├── test_time.cpp
    └── test_session.cpp
```
Agrupar arquivos se ficarem pequenos; responsabilidade importa mais que número de classes.

## 3. Dependências
```
Input / Renderer (Raylib)
           |
           v
       Session  -----> TimeHistory
           |
           v
       Simulation ----> HeroAI / Navigation / Combat
           |
           v
       WorldState + TileMap + Config
```
Nenhum componente do núcleo inclui Raylib. Renderer lê estado por referência const e converte coordenadas para tela; não altera HP nem posições. Input converte eventos em comandos; Session valida e processa. Simulation não conhece cristais, GUI, relógio de parede ou contagem de ciclos.

## 4. Modelo de estado
### Estado reversível
```cpp
// Esboço ilustrativo, não arquivo compilável.
using Tick = std::uint64_t;
using EntityId = std::uint32_t;

enum class HeroState { Exploring, Fighting, Resting, Fleeing, Dead };

struct WorldState {
    Tick tick;
    Hero hero;
    std::vector<Enemy> enemies;
    std::vector<Trap> traps;
    std::vector<Item> items;
    EntityId nextEntityId;
    // Estado integral do gerador pseudoaleatório caso seja usado.
    // Flags de cenário, timers e condições mutáveis de progressão.
};

struct SessionState {
    int crystals;
    int currentLoop;
    // Tela atual, modo temporal e controle de inputs.
};
```
Hero: ID, posição em mundo, vida/maxHP, estado FSM, alvo/destino (ID ou tile), progresso de rota, cooldown de ataque, indicadores de recuo e recuperação, temporizador de progresso. Enemy: ID, tipo, HP, posição, estado/target, origem, cooldown. Trap: tile, fase, tempo de fase e IDs já atingidos no pulso. Item: ID, posição, tipo, origem (nativo/temporal), consumido/ativo. Cenário estático (paredes, mapa, pontos de descanso) fora de snapshots; quaisquer alterações dinâmicas de tiles exigem inclusão no WorldState.

IDs nunca são ponteiros para elementos de vector; não armazenar referências que sobrevivam a resize/remoção/restauração. O cursor nextEntityId precisa retroceder junto do mundo. Se RNG existir, snapshot contém seu estado completo; não reseed por frame, não usar aleatoriedade baseada em tempo de parede. Preferir primeiro cenário determinístico sem RNG.

Estado NÃO reversível: cristais, número do ciclo (não permitir regressar a outro ciclo), configurações, recursos GPU, inputs já consumidos, modo de apresentação. O resultado de morte/vitória é derivado ao avaliar a simulação; a tela de decisão é comandada pela sessão. Histórico fica fora do snapshot para evitar recursão.

## 5. Relógio e loop
Passo fixo recomendado: 1/30 s de simulação (30 ticks por segundo). Históricos, timers de ataque e tempo de armadilhas em ticks inteiros ou quantização explícita. Posições em float/double; igualdade de estado para testes usa tolerância definida para ponto flutuante, comparações exatas para dados discretos.

No frame:
1. Ler input por evento. Processar menu/transições e comandos em ordem estável.
2. Se houve reset, pause, rewind ou transição de tela, limpar acumulador para não avançar tempo indevidamente naquele frame. Quando rodando em frames seguintes, acumular delta de parede limitado para evitar espiral após longas travadas; em 2× adicionar o dobro.
3. Enquanto accumulator >= fixedStep, respeitando limite de passos por frame (ex.: 8), simular um tick e salvar snapshot depois de todos os efeitos. Avaliar morte/vitória por tick; interromper imediatamente em terminal. Caso extrapole teto por travamento, descartar excesso documentado em vez de travar a janela.
4. Renderizar o estado atual e indicadores; em pause ou tela final, nenhum tick ocorre.
5. Nunca usar FPS como fonte das regras de combate. Testar mesma duração simulada em diferentes ritmos de frames.

Ordem de tick fixa: atualizar timers e fases de armadilhas; decidir IA; movimentar respeitando mapa; resolver interações e coleta; resolver armadilhas e ataques de entidades elegíveis; atualizar HP/clamp, mortes e FSM; incrementar tick; capturar snapshot; avaliar desfecho. Definir ordenação estável por ID para empates de alvos e ataques. Decidir elegibilidade de ataques simultâneos a partir do estado antes da aplicação dos danos se quiser mortes simultâneas; documentar implementação e manter prioridade de desfecho do GDD.

## 6. Histórico temporal
Use buffer circular de capacidade 301 amostras para 30 Hz × 10 s + snapshot inicial. Isso oferece tick atual e até 300 ticks anteriores. Não é necessário serializar para arquivo. Use cópias de WorldState com semântica de valor, inicialmente; meça memória/performance antes de otimizar.

- Inicialização de ciclo: limpar buffer, push do tick 0.
- Cada tick executado: push; se lotado, sobrescrever o mais antigo.
- Ação de inserir objeto durante pausa: substituir o snapshot do tick atual pelo estado pós-inserção, sem avançar tick. Evidência: objeto some ao voltar para tick anterior à criação; se inserido no tick 0, não há estado anterior acessível. Não pode existir histórico futuro divergente.
- Rewind: requer >= 30 ticks disponíveis (1 s); alvo = max(tickAtual - 300, tickMaisAntigo), com guarda contra underflow. Encontrar snapshot alvo, validar que está vivo e existe no ciclo; se não houver alvo elegível por regra de estado, rejeitar sem custo.
- Validar orçamento e elegibilidade primeiro; preparar estado restaurado, debitar custo uma vez ao confirmar operação; substituir WorldState pelo alvo; remover todos os snapshots posteriores, resetar acumulador e voltar ao modo normal rodando. Preservar número do ciclo e cristais.
- A história é uma linha temporal ramificada descartando o futuro original: ao avançar após rewind, os snapshots novos sobrescrevem a ramificação anterior. Sem fast-forward para futuro antigo.
- Garantir que campos mutáveis isolados fora do WorldState não alterem o resultado após restore (ex.: cache de path invalidado ou incluído).
- Rewind curto 1–10 s custa o mesmo preço (3). UI informa exatamente o tempo disponível em ticks convertido para segundos com precisão útil.

### Exemplo para testes
Tick 360, 10 cristais, histórico de 60 a 360. Pausa custa 1, insere poção por 2; cristais = 7. Rewind para tick 60 custa 3; cristais = 4. A poção criada no tick 360 some, HP/inimigos/traps/timers voltam ao estado de tick 60. Futuro antigo descartado. Uma ação R imediata sem 30 ticks anteriores rejeitada sem custo porque o alvo atual é o snapshot mais antigo retido.

## 7. IA e navegação
FSM — regras avaliadas a cada tick ou em intervalos sim determinísticos.
| Estado | Comportamento | Transição |
|---|---|---|
| Exploring | Segue rota de objetivo, busca poção disponível quando necessário | Inimigo próximo → Fighting; HP <= 30 → Fleeing |
| Fighting | Seleciona inimigo válido e ataca ao alcance | HP <= 30 → Fleeing; sem inimigo → Exploring |
| Fleeing | Vai para poção próxima alcançável ou santuário, evitando alvo quando possível | segura e HP >= 60 → Exploring; santuário seguro → Resting; fuga inviável → fallback combate |
| Resting | Recupera HP no santuário, sem combate ativo | HP >= 90 → Exploring; ameaçado → Fighting/Fleeing |
| Dead | HP = 0 | só rewind ou novo ciclo |

Não duplicar estado em enums incompatíveis. Um alvo escolhido por ID é revalidado se morto/ausente. Empate: distância, depois ID. Chefe é objetivo principal após zonas anteriores, e avanço é mensurável. Navegação preferida: BFS em grid 4-direções quando rota/destino muda, custo uniforme; mapa pequeno não exige A*. Se quiser rota de waypoints para caminho principal, manter BFS de emergência ou garantia equivalente para fuga e poções. Frenagem/chegada em waypoints sem overshoot. Bloqueios de parede e limites de mapa não podem ser ultrapassados por grandes deltas. Alvo de poção temporal deve ter caminho válido a partir do herói.

## 8. Contratos sugeridos (interfaces internas)
- Simulation::step(WorldState&, const TileMap&, const Config&): exatamente um tick; efeito determinístico.
- TimeHistory::record(const WorldState&), replaceCurrent(...), snapshotAt(Tick), truncateAfter(Tick), reset(...). O retorno deve deixar explícita ausência de snapshot; copiar alvo antes de invalidar storage.
- Session::tryCommand(Command): retorna sucesso/falha com motivo; custo só após validação; usa configuração central. Comandos: togglePause, rewind, toggleFastForward, placePotion(tile), acceptDeath, startNewRun.
- Scenario::initialWorld(): estado tick 0 e cenário associado, determinístico.
- Navigation::findPath(...): rota opcional; nenhum caminho tratado sem crash.
- Renderer::draw(const ViewModel&): apresentação somente leitura.

## 9. Build, configuração e execução
Alvos sugeridos: chronos_core (sem Raylib), chronos (aplicação), executáveis de teste; opções CMake CHRONOS_BUILD_GAME e BUILD_TESTING. O agente deve implementar as opções ou atualizar esta documentação para representar os nomes efetivos. Comandos planejados (validar após implementação):
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure

# Núcleo/testes sem exigir janela nem Raylib
cmake -S . -B build-headless -DCHRONOS_BUILD_GAME=OFF -DBUILD_TESTING=ON
cmake --build build-headless --parallel
ctest --test-dir build-headless --output-on-failure
```
Não inventar caminho de binário; README final deve dizer o comando efetivamente testado. Habilitar warnings razoáveis para compilador detectado. Debug assertion para invariantes importantes, mas testes não devem depender de assert que desaparece em Release. Sanitizers opcionais se compilador suportar, registrar resultado. Build Release como QA se houver tempo.

## 10. Limites
Não incluir serialização de save, rede, banco, ECS, físicas avançadas nem runtime de scripts. Evitar custo de copiar texturas/sounds em snapshots; não existem dentro do núcleo. A simulação determinística é objetivo para mesmo binário/ambiente e mesmos inputs por tick; não alegar determinismo binário entre todas as plataformas.
