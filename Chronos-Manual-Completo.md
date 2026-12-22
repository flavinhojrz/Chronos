# Chronos — Manual completo do projeto

Versão 0.1 • 22/12/2026

Este manual reúne os documentos do pacote de repositório. Para execução por agente, prefira extrair o ZIP, que preserva as instruções e o status como arquivos separados.


---

## Chronos — Ecos do Tempo
Documentação de desenvolvimento • versão 0.1 • 22/12/2026

### Comece aqui

Chronos é um RPG 2D top-down original no qual o jogador é o guardião do tempo, não o herói. O herói age sozinho; o jogador protege, redireciona e influencia a jornada gastando um recurso limitado. O objetivo do primeiro MVP é vencer uma expedição curta em uma sessão, provando que manipular o tempo é interessante.

Este pacote é uma especificação de projeto, não o código do jogo. Todos os parâmetros iniciais são propostas de design ajustáveis. Nenhuma implementação ou teste foi executado ainda.

#### Instalação do contexto no seu repositório

1. Crie uma pasta para o jogo no seu ambiente de desenvolvimento (preferencialmente WSL2 Ubuntu, caso continue usando esse ambiente).
2. Extraia o conteúdo de `Chronos-Documentacao.zip` na raiz dessa pasta/repositório. O arquivo AGENTS.md deve ficar na raiz, junto ao README.
3. Abra essa pasta no agente de programação escolhido (Codex, por exemplo). Dê acesso ao terminal e à edição dos arquivos da pasta.
4. Envie apenas o comando de início abaixo, uma vez:

> Leia AGENTS.md e os documentos indicados nele. Inspecione o ambiente, inicialize o projeto se necessário e execute o roadmap MVP na ordem definida. Trabalhe com autonomia até a entrega jogável, realizando testes, atualizando STATUS.md e registrando commits locais por etapa. Só me interrompa nos pontos de decisão obrigatória ou se houver bloqueio real.

5. Quando houver interrupção de sessão, reabra o mesmo repositório e envie: "Continue a partir de STATUS.md, verificando o Git e as evidências existentes antes de retomar."

Um agente não continua trabalhando sozinho quando sua sessão termina, salvo se a plataforma que você usa oferecer execução persistente. A documentação permite retomar sem voltar a esta conversa ou reconstruir o contexto.

### Índice

- AGENTS.md (`AGENTS.md`): regras de execução e autonomia da IA.
- 01 — Game Design Document (`docs/01-GDD.md`): proposta, mecânicas, mundo, HUD, regras e experiência.
- 02 — Arquitetura técnica (`docs/02-ARQUITETURA.md`): C++17, Raylib, simulação, IA e rewind.
- 03 — Roadmaps (`docs/03-ROADMAP.md`): MVP hoje, próximos marcos e critérios de escopo.
- 04 — Plano de ação (`docs/04-PLANO-DE-ACAO.md`): tarefas detalhadas em ordem, dependências e entregáveis.
- 05 — Testes e aceite (`docs/05-TESTES.md`): evidências automatizadas e roteiro jogável.
- 06 — Decisões e riscos (`docs/06-DECISOES.md`): registro, limitações e regras para mudança.
- STATUS.md (`STATUS.md`): estado vivo da execução; fonte de continuidade.

### Definição de entrega

Executável local com mapa, herói autônomo, combate, armadilha, cristais, pausa, rewind, aceleração, colocação de objeto, loops, chefe, vitória/derrota e reinício. Deve compilar, ter testes da lógica e permitir uma partida completa documentada. Não publicar nem enviar a repositório remoto sem pedido explícito.

---

## GDD — Game Design Document
Versão 0.1 | MVP experimental | nome provisório: Chronos — Ecos do Tempo

### 1. Visão e identidade
**Pitch:** Um herói entra em um reino amaldiçoado. Você é a entidade que controla o tempo. Ele escolhe o próprio caminho e você só pode intervir consumindo a energia que mantém o mundo funcionando.

**Fantasia do jogador:** observar o futuro acontecer, antecipar um desastre, mudar uma pequena circunstância e ver uma história diferente. O jogador não é um comandante dando ordens, mas uma presença invisível. O herói precisa parecer ter intenção, mesmo que a IA seja determinística.

- Gênero: RPG 2D top-down de observação e estratégia temporal; elementos roguelike.
- Plataforma MVP: desktop Linux/WSL2 com suporte gráfico disponível; portabilidade futura para Windows.
- Público: quem aprecia estratégia, RPGs, experimentação e narrativa emergente.
- Partida-alvo: 3–6 minutos de tempo real, com variação conforme intervenções. É uma meta de design, não um resultado medido.
- Idioma MVP: português brasileiro.
- Direção visual: pixel art estilizada em tiles lógicos 16×16; provisoriamente formas e sprites simples originais; escala inteira na janela.

#### Pilares
1. **Autonomia:** o herói explora, combate, recua e descansa sem comandos diretos.
2. **Consequência:** toda intervenção exige recurso; escolhas não podem ser desfeitas gratuitamente.
3. **Legibilidade:** o jogador entende o perigo e por que o herói tomou uma decisão.
4. **Experimentação:** rewind muda o contexto; repetir o mesmo estado sem interferência tende ao mesmo resultado.

### 2. Narrativa e cenário
O guardião do tempo desperta em um pequeno reino interrompido pela Maldição do Relógio. Um viajante parte de um santuário para destruir o guardião da maldição. A entidade não fala diretamente com ele; só consegue alterar o fluxo temporal ou tocar objetos enquanto tudo está imóvel.

MVP: uma única era e um mapa compacto. Não há diálogos, história ramificada, mundo aberto nem múltiplas cidades implementados. A jornada simula a passagem da segurança ao perigo.

| Zona | Objetivo | Elementos |
|---|---|---|
| Santuário | Começo seguro e recuperação | Spawn, ponto de descanso |
| Caminho | Mostrar descoberta e ameaça | Árvore/rocha, poção, inimigo simples |
| Ruínas | Exigir observação e intervenção | Corredor, armadilha pulsante, cobertura |
| Câmara | Clímax | Chefe, espaço de fuga |

Mapa inicial sugerido: 32×20 tiles, escala gráfica 2–3× conforme janela, HUD separado. O agente pode ajustar dimensões para caber com legibilidade. Rota principal conectada com pequenos desvios e ao menos um ponto de fuga utilizável; sem geração procedural no MVP. Faça uma rota em grade e verifique que é navegável.

### 3. Ciclo de uma partida
1. Iniciar no santuário com cristais e herói vivo.
2. O herói alterna exploração, luta, descanso e fuga, rumo às ruínas.
3. O jogador observa as intenções do herói, vida, perigos e reserva.
4. Pode congelar o mundo, inserir uma ajuda, retroceder ou acelerar.
5. Inimigos e objetos reagem conforme a simulação.
6. Chefe derrotado e herói vivo: vitória.
7. Herói morto: janela de decisão congelada; jogador pode pagar rewind se elegível, ou aceitar novo ciclo. Sem rewind elegível e sem cristais, ainda pode tentar novo ciclo; zero cristais não significa automaticamente derrota.
8. Reinício do ciclo restaura o mapa e herói iniciais, preserva cristais não gastos e incrementa contador de loops; começa com uma semente determinística de cenário (constante no MVP).
9. Limite de 3 ciclos por expedição: ao aceitar a terceira morte, derrota definitiva da expedição. Novo jogo começa sessão nova, com orçamento inicial e contador 1.

**Prioridade de desfecho:** se herói e chefe morrerem no mesmo tick, morte do herói prevalece. Durante a tela de morte não há avanço de simulação. A escolha de aceitar morte no último ciclo encerra a expedição, mesmo que ainda restem cristais. O jogador pode sempre abandonar a expedição e começar outra mediante comando explícito, sem vender isso como preservação roguelike.

### 4. Controles e intervenções
| Entrada | Efeito | Cristais | Regra |
|---|---|---:|---|
| Espaço | Pausar ou retomar | 1 ao entrar em pausa | Retomar é gratuito; sem pausa paga durante morte/vitória/derrota |
| R | Voltar até 10 s de simulação | 3 por ação válida | Exige pelo menos 1 s de histórico; se menos de 10 s, volta ao snapshot mais antigo elegível |
| F | Alternar normal/2× | 1 ao ativar 2× | Desativar é gratuito; indisponível em pause e telas finais |
| Mouse esquerdo | Colocar poção temporal no tile destacado | 2 por colocação válida | Somente em pausa paga; tile transitável, vazio, alcançável, sem armadilha; uma poção temporal ativa por vez |
| Enter | Começar/aceitar morte/novo jogo na tela apropriada | 0 | Confirma explicitamente transição de tela |

Rewind funciona durante execução, pausa ou decisão de morte; não após vitória/derrota definitiva. É instantâneo no primeiro MVP, retorna para velocidade normal e fluxo rodando se herói estiver vivo. A UI mostra o intervalo possível antes de usar e feedback se não for permitido. Sem uso parcial/inválido e sem custo se não houver efeito; cada evento de tecla é por pressionamento, não por frame segurado.

**Objeto de ajuda:** poção temporal coleta automaticamente quando o herói passa pelo tile ou a busca em curto alcance com pouca vida. Recupera 30 HP, limitada à vida máxima. Não ressuscita. O jogador não escolhe a rota nem arrasta o herói. Pausa permite planejamento sem limite de duração; o custo de 1 é por entrada, não por segundo.

**Aceleração:** dobra a taxa de todos os eventos da simulação; não torna o herói invencível, não altera sua velocidade relativa aos inimigos nem evita uma armadilha por si só. Serve para avançar trechos seguros e corre risco de diminuir tempo real de reação. Não incluir infecção de feridas na primeira versão; isso exigiria sistema adicional. Aceleração de todo o mundo não encurta prazos em tempo simulado.

### 5. Economia e persistência
| Parâmetro inicial | Valor |
|---|---:|
| Cristais no início da expedição | 10 |
| Cristais recebidos durante MVP | 0 |
| Pausa | 1 |
| Rewind | 3 |
| 2× | 1 |
| Colocar poção | 2 |
| Limite de ciclos por expedição | 3 |

Cristais inteiros não negativos. Custos validados antes de alterar o mundo; operação válida debitada uma vez, não reembolsável por rewind ou morte. Não há compra, venda, farm, recompensa por loop ou bônus de modo fácil no MVP. Após rewind, objetos criados depois do alvo podem desaparecer e consumidos antes do rewind podem reaparecer se existiam no snapshot; custo continua gasto. Após morte aceita, mapa reseta, incluindo poções temporais; nenhum custo é recuperado.

Progressão roguelike inicial consiste em conhecimento do jogador e recurso sobrevivente; não há desbloqueio permanente no MVP. Evolução futura: novos poderes liberados por feitos, balanceados entre ciclos. Não descaracterizar a premissa limitada.

### 6. Herói, inimigos e combate
Valores de referência (sujeitos aos testes de balanceamento):
| Entidade | HP | Dano por ataque | Intervalo | Alcance |
|---|---:|---:|---:|---:|
| Herói | 100 | 15 | 0,8 s | 1 tile |
| Sentinela | 30 | 8 | 1,2 s | 1 tile |
| Guardião (chefe) | 90 | 20 | 1,5 s | 1 tile |

- Herói: velocidade sugerida 2,5 tiles/s; herói e inimigos se aproximam para atacar, permanecem parados quando em alcance. Não atravessam parede.
- Patrulhas iniciais: duas sentinelas em zonas de perigo; mantenha interação simples e evite perseguição infinita usando raio de agressão e limite de retorno.
- Armadilha: ciclo de 3 s, aviso por 1 s e fase ativa por 0,5 s, restante inativa; 35 HP por ativação por entidade, no máximo uma vez por pulso. Deve existir sinal de aviso visual antes do dano.
- Descanso no santuário: recupera 15 HP/s enquanto não lutar; para em 90% de vida e volta à exploração. Pode ajustar para garantir que o herói não fique eternamente preso.
- Poção nativa no mapa: uma, recupera 30 HP; consumir recupera até 100. Usar automaticamente quando HP < 80, caso acessível.
- HeroAI: procura objetivo principal, busca alvo de combate próximo, recua se <= 30 HP, busca poção ou descanso seguro; retoma exploração ao atingir >= 60 HP fora de combate (se descansando no santuário, aguarda 90%).
- Chefe: clareza de ataque e cooldown; nenhuma fase complexa exigida. Ativar quando o herói entra no raio definido.
- Progresso sem softlock: na ausência de rota segura para fuga, tentar último recurso de combate ou rota alternativa; não esperar eternamente. Se sem progresso por 5 s de simulação, recalcular destino e tentar rota viável; se ainda impossibilitado, registrar diagnóstico e usar regra explícita de fallback, não teleportar.

O agente deve observar runs sem intervenção e com intervenções. A partida ideal torna a ajuda valiosa sem tornar a vitória dependente de sorte ou ações invisíveis. Não é requisito que o herói sempre morra sem intervenção; é requisito haver pelo menos uma situação reproduzível na qual a intervenção salva o herói. Testar cenário e calibrar parâmetros com evidência, não inventar resultados.

### 7. Interface e feedback
Layout: mapa à esquerda/centro; faixa lateral ou inferior com HP do herói, cristais atuais, estado/objetivo do herói, ciclo 1/3, velocidade e botões/teclas. Linha temporal indica histórico restante em segundos (máximo 10) e disponibilidade de rewind. Mostrar pausa com tintura leve e texto; não esconder mapa. Mostrar apenas instruções úteis. Estados de tela: título/começar, partida, decisão de morte, vitória, derrota.

Ações inválidas mostram motivo breve (cristais insuficientes, histórico insuficiente, tile inválido). Sinalize armadilha por cor e forma/ícone, HP e inimigo-alvo legíveis; controles devem funcionar por teclado e botão quando aplicável. Para poção, destaque válido/inválido no mapa e mostre custo. Alerta de vida crítica e feedback distinto de rewind. Áudio é opcional; não bloquear o MVP se indisponível.

### 8. Futuro (fora do MVP)
- Reino com taverna, missões, dungeon e herói com personalidade.
- Rewind seletivo, ecos temporais, objetos variados e progressão por loops.
- Eventos persistentes entre eras e desbloqueio de poderes.
- Inventário, equipamento, decisões morais, diário emergente.
- Pixel art original, trilha própria, configurações e acessibilidade ampliada.

---

## Arquitetura técnica — C++17
Documento normativo para o MVP. Nomes são propostas de classes e funções próprias, não APIs de biblioteca.

### 1. Escolhas e restrições
- C++17 com STL para núcleo e testes. Raylib para janela, desenho, teclado/mouse e, futuramente, áudio. CMake para build; CTest para registrar executáveis de teste.
- Verificar compilador, CMake, Git, Raylib e disponibilidade de display no ambiente real. Não presumir que WSLg está ativo. Fixar versão de Raylib após consulta às fontes oficiais, preferir configuração reproduzível; manter opção de compilar testes sem Raylib nem display.
- Dados de entidades em structs de valor; evitar ECS, física complexa, threads, scripting, serviços e frameworks desnecessários.
- O repositório deve compilar o núcleo sem dependência de janela. Código C++ para lógica, apresentação e testes; CMakeLists e Markdown não são código de gameplay.

### 2. Organização proposta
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

### 3. Dependências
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

### 4. Modelo de estado
#### Estado reversível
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

### 5. Relógio e loop
Passo fixo recomendado: 1/30 s de simulação (30 ticks por segundo). Históricos, timers de ataque e tempo de armadilhas em ticks inteiros ou quantização explícita. Posições em float/double; igualdade de estado para testes usa tolerância definida para ponto flutuante, comparações exatas para dados discretos.

No frame:
1. Ler input por evento. Processar menu/transições e comandos em ordem estável.
2. Se houve reset, pause, rewind ou transição de tela, limpar acumulador para não avançar tempo indevidamente naquele frame. Quando rodando em frames seguintes, acumular delta de parede limitado para evitar espiral após longas travadas; em 2× adicionar o dobro.
3. Enquanto accumulator >= fixedStep, respeitando limite de passos por frame (ex.: 8), simular um tick e salvar snapshot depois de todos os efeitos. Avaliar morte/vitória por tick; interromper imediatamente em terminal. Caso extrapole teto por travamento, descartar excesso documentado em vez de travar a janela.
4. Renderizar o estado atual e indicadores; em pause ou tela final, nenhum tick ocorre.
5. Nunca usar FPS como fonte das regras de combate. Testar mesma duração simulada em diferentes ritmos de frames.

Ordem de tick fixa: atualizar timers e fases de armadilhas; decidir IA; movimentar respeitando mapa; resolver interações e coleta; resolver armadilhas e ataques de entidades elegíveis; atualizar HP/clamp, mortes e FSM; incrementar tick; capturar snapshot; avaliar desfecho. Definir ordenação estável por ID para empates de alvos e ataques. Decidir elegibilidade de ataques simultâneos a partir do estado antes da aplicação dos danos se quiser mortes simultâneas; documentar implementação e manter prioridade de desfecho do GDD.

### 6. Histórico temporal
Use buffer circular de capacidade 301 amostras para 30 Hz × 10 s + snapshot inicial. Isso oferece tick atual e até 300 ticks anteriores. Não é necessário serializar para arquivo. Use cópias de WorldState com semântica de valor, inicialmente; meça memória/performance antes de otimizar.

- Inicialização de ciclo: limpar buffer, push do tick 0.
- Cada tick executado: push; se lotado, sobrescrever o mais antigo.
- Ação de inserir objeto durante pausa: substituir o snapshot do tick atual pelo estado pós-inserção, sem avançar tick. Evidência: objeto some ao voltar para tick anterior à criação; se inserido no tick 0, não há estado anterior acessível. Não pode existir histórico futuro divergente.
- Rewind: requer >= 30 ticks disponíveis (1 s); alvo = max(tickAtual - 300, tickMaisAntigo), com guarda contra underflow. Encontrar snapshot alvo, validar que está vivo e existe no ciclo; se não houver alvo elegível por regra de estado, rejeitar sem custo.
- Validar orçamento e elegibilidade primeiro; preparar estado restaurado, debitar custo uma vez ao confirmar operação; substituir WorldState pelo alvo; remover todos os snapshots posteriores, resetar acumulador e voltar ao modo normal rodando. Preservar número do ciclo e cristais.
- A história é uma linha temporal ramificada descartando o futuro original: ao avançar após rewind, os snapshots novos sobrescrevem a ramificação anterior. Sem fast-forward para futuro antigo.
- Garantir que campos mutáveis isolados fora do WorldState não alterem o resultado após restore (ex.: cache de path invalidado ou incluído).
- Rewind curto 1–10 s custa o mesmo preço (3). UI informa exatamente o tempo disponível em ticks convertido para segundos com precisão útil.

#### Exemplo para testes
Tick 360, 10 cristais, histórico de 60 a 360. Pausa custa 1, insere poção por 2; cristais = 7. Rewind para tick 60 custa 3; cristais = 4. A poção criada no tick 360 some, HP/inimigos/traps/timers voltam ao estado de tick 60. Futuro antigo descartado. Uma ação R imediata sem 30 ticks anteriores rejeitada sem custo porque o alvo atual é o snapshot mais antigo retido.

### 7. IA e navegação
FSM — regras avaliadas a cada tick ou em intervalos sim determinísticos.
| Estado | Comportamento | Transição |
|---|---|---|
| Exploring | Segue rota de objetivo, busca poção disponível quando necessário | Inimigo próximo → Fighting; HP <= 30 → Fleeing |
| Fighting | Seleciona inimigo válido e ataca ao alcance | HP <= 30 → Fleeing; sem inimigo → Exploring |
| Fleeing | Vai para poção próxima alcançável ou santuário, evitando alvo quando possível | segura e HP >= 60 → Exploring; santuário seguro → Resting; fuga inviável → fallback combate |
| Resting | Recupera HP no santuário, sem combate ativo | HP >= 90 → Exploring; ameaçado → Fighting/Fleeing |
| Dead | HP = 0 | só rewind ou novo ciclo |

Não duplicar estado em enums incompatíveis. Um alvo escolhido por ID é revalidado se morto/ausente. Empate: distância, depois ID. Chefe é objetivo principal após zonas anteriores, e avanço é mensurável. Navegação preferida: BFS em grid 4-direções quando rota/destino muda, custo uniforme; mapa pequeno não exige A*. Se quiser rota de waypoints para caminho principal, manter BFS de emergência ou garantia equivalente para fuga e poções. Frenagem/chegada em waypoints sem overshoot. Bloqueios de parede e limites de mapa não podem ser ultrapassados por grandes deltas. Alvo de poção temporal deve ter caminho válido a partir do herói.

### 8. Contratos sugeridos (interfaces internas)
- Simulation::step(WorldState&, const TileMap&, const Config&): exatamente um tick; efeito determinístico.
- TimeHistory::record(const WorldState&), replaceCurrent(...), snapshotAt(Tick), truncateAfter(Tick), reset(...). O retorno deve deixar explícita ausência de snapshot; copiar alvo antes de invalidar storage.
- Session::tryCommand(Command): retorna sucesso/falha com motivo; custo só após validação; usa configuração central. Comandos: togglePause, rewind, toggleFastForward, placePotion(tile), acceptDeath, startNewRun.
- Scenario::initialWorld(): estado tick 0 e cenário associado, determinístico.
- Navigation::findPath(...): rota opcional; nenhum caminho tratado sem crash.
- Renderer::draw(const ViewModel&): apresentação somente leitura.

### 9. Build, configuração e execução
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

### 10. Limites
Não incluir serialização de save, rede, banco, ECS, físicas avançadas nem runtime de scripts. Evitar custo de copiar texturas/sounds em snapshots; não existem dentro do núcleo. A simulação determinística é objetivo para mesmo binário/ambiente e mesmos inputs por tick; não alegar determinismo binário entre todas as plataformas.

---

## Roadmaps do produto e da engenharia

### 1. Meta de hoje: MVP 0.1
Janela de aproximadamente 8 horas de trabalho efetivo, não uma promessa de entrega. Dependências e debugging podem ampliar o prazo. As estimativas abaixo são alocação de foco; o agente deve seguir sem gastar tempo artificialmente se terminar antes.

| Marco | Duração | Acumulado | Saída verificável |
|---|---:|---:|---|
| M0 | 30 min | 0h30 | Build e janela mínima; núcleo testável sem gráfico |
| M1 | 45 min | 1h15 | Mapa navegável, render provisório e colisões |
| M2 | 1h | 2h15 | Herói autônomo com FSM e rota |
| M3 | 1h | 3h15 | Combate automático, armadilha e morte |
| M4 | 1h30 | 4h45 | Pausa, 2× e rewind consistente |
| M5 | 1h | 5h45 | Economia, poção e validações |
| M6 | 45 min | 6h30 | Ciclos, decisão pós-morte e derrota |
| M7 | 1h | 7h30 | Chefe, HUD, título, vitória e partida completa |
| M8 | 30 min | 8h00 | Testes, balanço inicial, instruções e entrega |

Caminho crítico: M0 → M1 → M2 → M3 → M4 → M5 → M6 → M7 → M8. Núcleo e testes são incrementais; não deixar toda validação para M8. Se houver duas implementações independentes, manter uma única fonte de regras. O usuário não precisa aprovar cada passo.

#### Regras de corte de escopo
Se tempo for curto, nesta ordem: descartar áudio, animações decorativas, efeitos de transição sofisticados, fontes externas, complexidade de mapa, variedade de inimigos e acabamento de menu. Não cortar o controle temporal, orçamento finito, autonomia, reinício de morte, objeto temporal ou condição de vitória. Se um item obrigatório não for possível hoje, declarar que o MVP não está completo, mostrar o que funciona e deixar tarefa de retomada precisa.

### 2. V0.2 — Polimento do protótipo (1–3 dias estimados)
Pré-requisito: 0.1 jogável, rewind validado e feedback humano.
- Ajuste de velocidade, custos, HP e duração de partida com sessões observadas.
- Animações simples de herói/inimigos e armadilha, áudio original/licenciado; clareza dos ataques e eventos.
- UI com navegação por teclado, opção de escala, volume e contraste.
- Pacote Linux e teste Windows, se houver ambiente real.
- Medir FPS, memória do histórico, falhas e taxa de sucesso em testes; registrar máquina/semente e amostra.

Gate: usuário consegue compreender e vencer sem explicação do desenvolvedor; não há bugs de rewind abertos bloqueantes.

### 3. V0.3 — Identidade roguelike (aproximadamente 1–2 semanas)
- Novos poderes desbloqueáveis por feitos e loops; definir metaprogressão sem farm infinito.
- Três layouts originais ou variações controladas por seed; replay de seed para depurar.
- Variedade de inimigos/armadilhas, itens temporais e escolhas estratégicas.
- Diário de eventos por partida e tutorial integrado.
- Persistência local de desbloqueios com versão explícita de esquema, caso necessária.
Gate: pelo menos duas estratégias distintas, decisões de gasto relevantes em múltiplas runs.

### 4. V0.4 — RPG emergente (aproximadamente 2–4 semanas)
- Vila e taverna, missões simples, dungeon e descanso.
- Personalidade do herói parametrizada (coragem, prudência, curiosidade) e intenções legíveis.
- Progressão do herói, atributos/equipamentos mínimos e eventos de história.
- Reavaliar snapshot de todos os novos dados e invariantes temporais.
Gate: comportamentos distintos do herói geram jornadas compreensíveis, sem necessidade de controlar manualmente.

### 5. V1.0 — Vertical slice / lançamento futuro
- Uma campanha curta coesa, identidade visual original, música licenciada ou própria, acessibilidade e menus completos.
- Distribuição desktop, revisão de licenças, relatórios de crash locais, testes de instalação em plataformas suportadas.
- Feedback de jogadores externos, ajustes de balanceamento e estabilidade.
Prazo será estimado após V0.3; não há compromisso nem escopo comercial fechado.

### 6. Indicadores de qualidade
Não medir diversão só pelo FPS. Em sessões reais de teste, registrar se a pessoa entendeu o papel de entidade, a razão do dano, a utilidade do rewind, e se quis tentar outra run. Coletar duração, intervenções, cristais restantes, mortes e resultado manualmente (sem telemetria externa no MVP).

---

## Plano de ação executável por agente
Esta é a fila operacional. Cada tarefa precisa de evidência, não apenas código escrito. IDs são estáveis e referenciados em STATUS.md. A IA deve seguir a ordem por dependência, implementando/validando/registrando sem esperar aprovação intermediária.

### M0 — Fundação
#### T01 — Preflight e repositório (dep.: nenhuma)
- Inspecionar ambiente e Git; identificar compilador, CMake, Raylib, display, versões e restrições.
- Inicializar Git se pasta nova; criar .gitignore e estrutura mínima; evitar sobrescrever arquivos do usuário.
- Definir forma reproduzível de resolver Raylib após verificar documentação/disponibilidade; pin de versão real. Se dependência faltar, implementar núcleo headless enquanto resolve; pedir autorização apenas se instalação/rede exigir.
- Aceite: STATUS.md contém comandos e versões realmente constatados; build planejado e restrições conhecidas.

#### T02 — Build e game loop (dep.: T01)
- Configurar targets CMake núcleo, app e testes; opção headless; smoke test do núcleo.
- Abrir janela e renderizar protótipo mínimo; input de sair; clamp delta/passo fixo inicialmente vazio.
- Aceite: configure/build/CTest passam; janela abre se display presente. Registrar manual pendente se não houver display.

### M1 — Mundo
#### T03 — Tiles e cenário (dep.: T02)
- Implementar TileMap, limites, tipos de tiles (piso, parede, santuário, armadilha, spawn), cenário determinístico.
- Desenhar mapa e objetos provisórios originais. Layout compatível com HUD e mouse.
- Verificar conectividade das zonas e pontos de descanso, saída e chefe.
- Aceite: teste de grid e coordenadas fora do mapa; teste de caminho entre principais zonas.

#### T04 — Movimento e colisões (dep.: T03)
- Dados mínimos do herói; deslocamento por rota em unidades de mundo; wall/bounds collision, chegada a waypoint.
- Implementar BFS 4-direções ou garantia equivalente de rota e fuga.
- Aceite: herói não passa por parede, alcança destino, rota impossível é tratada, movimento não depende do FPS.

### M2 — Herói autônomo
#### T05 — FSM (dep.: T04)
- Criar estados e intenção; rota de exploração, recuo e descanso; selecionar destino determinístico.
- Expor estado/objetivo do herói ao HUD mínimo e logs de debug.
- Aceite: caminha por conta própria ao objetivo; testes de transição e fallback sem travamento; nenhuma tecla altera diretamente herói.

### M3 — Ameaças
#### T06 — Combate e itens nativos (dep.: T05)
- Inimigos, agressão/cooldown, seleção de alvo, aproximação, HP, dano, morte.
- Implementar poção nativa, recuperação e recuo. Manter IDs estáveis e timers reversíveis.
- Aceite: combate automático reproduzível, dano no cooldown correto, HP clamp, consumo único, fuga e descanso testados.

#### T07 — Armadilha telegráfica (dep.: T06)
- Fases temporizadas aviso/ativa/inativa; dano uma vez por entidade por pulso; apresentação legível.
- Cenário de teste em corredor, com chegada do herói ao perigo.
- Aceite: dano somente na fase ativa, sem dano cumulativo indevido por frame; aviso visível; morte exercitável.

### M4 — Tempo
#### T08 — Histórico e rewind (dep.: T07)
- WorldState completo, buffer com 301 registros, snapshot inicial e de cada tick.
- Restaurar até 300 ticks, descartar futuro, não atravessar ciclos, limpar acumulador.
- Testar restauração de HP, posição, cooldown, target, itens, armadilhas, IDs e RNG (se utilizado); comparar reprodução sem mudanças.
- Aceite: testes H01–H05, H08 de docs/05-TESTES.md e sem referências inválidas.

#### T09 — Relógio e comandos (dep.: T08)
- Integrar normal, pausa e 2×; leitura de tecla por borda; respeito às telas.
- Proibir ticks durante pausa/morte e normalizar modo após rewind.
- Aceite: testes S01–S04 e H07; sem avanço nem custo por tecla mantida.

### M5 — Economia
#### T10 — Contabilidade de cristais (dep.: T09)
- Formalizar Session com saldo inicial, custos e validação de comandos; separar WorldState reversível.
- Rejeitar ações sem saldo/histórico, sem débito; não permitir recuperação temporal do saldo.
- Aceite: testes E01–E05; exemplo do documento de arquitetura reproduzido.

#### T11 — Poção temporal (dep.: T10)
- Mouse transforma coordenada de tela em tile; destacar local válido; inserir durante pausa paga por dois cristais, no máximo uma ativa.
- Verificar tile transitável, desocupado, seguro e caminho. Atualizar snapshot do tick atual; testar consumo e reversão.
- Aceite: E06–E08 e H06; HUD exibe motivo em ação inválida; herói pode escolher pegar auxílio.

### M6 — Loops
#### T12 — Morte, intervenção e reinício (dep.: T11)
- Tela de decisão, rewind elegível ou aceitar morte.
- Reset de mundo e buffer, manter saldo, incrementar loop; derrota na terceira morte aceita.
- Aceite: L01–L05 e L07; nenhuma ação temporal atravessa ciclos; novo jogo é explícito.

### M7 — Partida completa
#### T13 — Chefe e condições terminais (dep.: T12)
- Guardião, arena, combate e condição vitória com herói vivo; morte simultânea tem precedência.
- Preparar cenário de QA em que uma intervenção evita morte; calibrar cenário principal sem trap inevitável.
- Aceite: vitória alcançável; derrota reproduzível; testes L06 e M01–M03 quando display disponível.

#### T14 — Interface jogável (dep.: T13)
- Tela inicial simples, indicador vida/cristais/ciclo/estado/velocidade, histórico, ajuda contextual, botões/atalhos.
- Tela morte, vitória e derrota; mensagens para inválidos e cursor de poção, sinais de armadilha.
- Aceite: M04–M08; o jogo comunica regras sem depender deste PDF/doc; verificar janela em resolução real.

### M8 — Entrega
#### T15 — Regressão e balanceamento (dep.: T14)
- Rodar todas as suítes, Debug e se possível Release, warnings e sanitizers opcionais.
- Executar cenários de QA, ao menos uma rota sem intervenção e uma com intervenção; anotar resultado real. Corrigir bloqueantes, medir sem gastar tempo em polimento.
- Se não houver display, usar simulação de comandos headless e documentar o que falta.
- Aceite: checklist de docs/05-TESTES.md preenchido com resultados; nenhuma regressão bloqueante conhecida omitida.

#### T16 — Handoff (dep.: T15)
- Atualizar README com instalação/build/execução real, controles e dependências; STATUS.md com resultados; registrar decisões, commits e limitações.
- Deixar artefato/binário local quando possível (não versionar build); opcionalmente capturas de jogo se ambiente permitir.
- Revisar Git e entregar resumo: o que feito, evidência, como rodar, pendências e recomendação do próximo marco.
- Aceite: outro agente ou Flávio conseguem retomar e rodar sem referência a uma conversa externa.

### Fluxo para bloqueio
1. Registre comando e erro exato.
2. Faça diagnóstico com arquivos/logs/doc oficial; tente alternativas seguras e relevantes.
3. Se tarefa puder ser desacoplada (GUI sem display, por exemplo), prossiga com núcleo e testes. Marque dependente pendente.
4. Se faltar autorização, apresente UMA pergunta objetiva com opções e recomendação; continue outras tarefas independentes.
5. Se acabar a janela do dia, preserve último build estável e evidência; indique a primeira tarefa pendente e como retomar. Não marque entrega incompleta como sucesso.

### Prompt de retomada de outra IA
> Leia AGENTS.md, README.md, STATUS.md e documentos referenciados. Inspecione o Git, verifique as evidências e retome a primeira tarefa incompleta do plano. Não reimplemente o que foi validado. Atualize STATUS e commits a cada etapa, resolva problemas com autonomia dentro do escopo e finalize com build, testes e instruções reais.

---

## Plano de testes, evidências e aceite
Todos os testes aqui são especificações; ainda não foram executados. O agente deve transformar casos do núcleo em testes C++ determinísticos, registrá-los no CTest e conservar os IDs nos nomes/relatórios. Use fixtures pequenas, sem display, e cenários integrados. Testar lógica real, não duplicar a implementação no próprio teste.

### 1. Mundo, IA e combate
| ID | Cenário e ação | Resultado esperado |
|---|---|---|
| W01 | BFS de spawn até objetivo com paredes | Rota contígua em tiles transitáveis |
| W02 | Tile isolado ou fora do mapa | Rota inválida sem acesso fora de bounds |
| W03 | Movimento de vários ticks em direção à parede | Entidade nunca cruza obstáculo |
| A01 | Herói inicia sem entradas | Avança autonomamente em direção ao destino |
| A02 | Inimigo vivo entra no raio | Herói entra em luta, alvo válido |
| A03 | HP cai para 30 com caminho seguro | Foge para recuperação; retoma após limiar |
| A04 | Chega ao santuário sem ameaça | Cura limitada a HP máximo, sai ao chegar a 90 HP |
| A05 | Alvo removido ou rota de fuga impossível | Revalida ID ou usa fallback; sem crash/espera eterna |
| A06 | Dois inimigos equidistantes | Empate resolvido deterministamente por ID |
| C01 | Ataques no alcance durante vários ticks | Dano e cooldown previstos; sem dano extra por frame |
| C02 | Fora do alcance e/ou entidade morta | Sem ataque inválido |
| C03 | Poção com HP <80, coleta repetida | Cura limitada, uma coleta por existência |
| C04 | Armadilha em aviso, ativa e inativa | Dano só ativa; uma vez por pulso por entidade |
| C05 | Dano maior que HP | HP 0, estado morto, sem HP negativo |

### 2. Relógio e história
| ID | Cenário e ação | Resultado esperado |
|---|---|---|
| S01 | Pausar e esperar vários frames | Tick, HP, timers e posições não mudam |
| S02 | Mesma duração de parede em normal/2× (sem terminais, sem saturar limite) | Aproximadamente dobro de ticks, regras por tick iguais |
| S03 | Mesma duração de simulação com frequências de render diferentes, sem cap excessivo | Estado equivalente, sem depender do FPS |
| S04 | Segurar tecla e soltar; repetir ação | Somente um comando por pressionamento |
| H01 | 360 ticks de histórico a 30 Hz | Até 301 amostras, intervalo de 60 a 360 |
| H02 | Rewind do tick 360 | Tick 60 com posição, HP e estado equivalentes |
| H03 | Rewind durante primeiros 0,5 s | Rejeitado sem alteração; a partir de 1 s retorna parcial |
| H04 | Alterar cooldown, alvo, inimigo morto, trap, item e ID após alvo | Restore reverte cada campo mutável e consumo |
| H05 | Rewind e avançar com mesmos comandos por tick, sem efeitos externos | Mesmo mundo (RNG restaurado se existir) |
| H06 | Colocar poção no tick 360 e voltar para 60 | Objeto some, custo preservado |
| H07 | Rewind enquanto rodando, pausado e em decisão de morte | Modo normal, acumulador limpo, herói vivo no alvo |
| H08 | Rewind, alterar um contexto, avançar | Histórico futuro descartado; próximo rewind acessa somente nova trajetória; sem regressar a outro ciclo |

### 3. Economia
| ID | Cenário e ação | Resultado esperado |
|---|---|---|
| E01 | Nova expedição | 10 cristais |
| E02 | Pausar, retomar, ativar/desativar 2× | Débito 1 em cada ativação, nenhum na desativação |
| E03 | Saldo 2, pedir rewind elegível | Rejeitado, saldo e mundo intactos |
| E04 | Realizar rewind, morrer, aceitar ciclo | Nenhum custo reembolsado, saldo >= 0 |
| E05 | Repetir ação inválida ou pressionamento mantido | Sem débito ou efeito extra |
| E06 | Inserir fora de pausa, em parede, tile ocupado, trap ou sem caminho | Rejeitado; sem débito |
| E07 | Inserção válida e tentativa de segunda antes de consumo | Primeiro custa 2 e cria objeto; segundo rejeitado |
| E08 | Pausar (10→9), criar poção (9→7), voltar 10 s (7→4) | Estado e saldo conforme exemplo da arquitetura |

### 4. Sessão, terminais e ciclos
| ID | Cenário e ação | Resultado esperado |
|---|---|---|
| L01 | HP do herói chega a 0 | Decisão de morte; mundo congelado |
| L02 | Morte com saldo e histórico elegíveis; acionar R | Recupera estado vivo, mesmo loop, custo 3 |
| L03 | Aceitar morte no ciclo 1 ou 2 | Novo mundo, ciclo incrementado, saldo preservado |
| L04 | Após reset tentar rewind | Sem histórico anterior; rejeitado |
| L05 | Aceitar terceira morte | Derrota definitiva, nenhuma ação temporal |
| L06 | Chefe morto com herói vivo / ambos mortos mesmo tick | Vitória no primeiro; decisão de morte no segundo |
| L07 | Novo jogo após terminal | Saldo 10, loop 1, mapa inicial e histórico do tick 0 |

### 5. QA manual e testes de partida
| ID | Instrução | Evidência/aceite |
|---|---|---|
| M01 | Abrir jogo real, iniciar e observar pelo menos um ciclo sem intervir | Autonomia, combate/armadilha; registrar resultado (não predeterminado) |
| M02 | Reproduzir cenário conhecido: deixe herói sofrer dano, volte e coloque ajuda | Demonstração salva o herói de situação que seria fatal, ou evidência equivalente em fixture + teste jogável |
| M03 | Completar caminho até derrotar chefe | Vitória real sem controlar diretamente o herói |
| M04 | Usar Space, R, F e mouse; tentar inválidos | Feedback claro, teclas e custos coerentes |
| M05 | Jogar até morrer e aceitar ciclos | Saldo preservado, ciclo e derrotas visíveis, reinício funciona |
| M06 | Observar tamanho e escala de janela, imagens/textos e click mapping | Sem cortes/overlaps ilegíveis, seleção correta dos tiles |
| M07 | Simular pouca vida e cristais zero | Alertas e motivos claros; ainda é possível retomar tempo e aceitar morte |
| M08 | Recomeçar após vitória e após derrota | Sessão inicia limpa, sem estado antigo |

Sugestão de fixture para M02: estabelecer herói com vida baixa em um corredor e uma armadilha com pulso letal iminente, caminho transitável antes da armadilha, histórico >=1 s e saldo suficiente. Fornecer um caminho para o herói coletar poção após rewind + pause, mudando o resultado sem comandos diretos. Isso verifica mecanismo de resgate controlado; cenário principal também precisa ser testado separadamente. Não falsear vitória no cenário normal usando fixture.

### 6. Matriz de entrega
| Requisito de MVP | Evidência mínima |
|---|---|
| Jogo C++ e build reproduzível | Build real e instruções verificadas |
| Mapa e IA autônoma | W/A + M01 |
| Combate e ameaça | C + M01 |
| Manipulação temporal | S/H + M02, M04 |
| Economia finita | E + M04, M07 |
| Objeto durante pausa | E06/E07/E08 + M02/M04 |
| Loops e derrota | L + M05, M08 |
| Chefe e vitória | L06 + M03 |
| UI legível | M04–M08 |
| Continuidade do agente | STATUS, README e decisões atualizados |

### 7. Relatório de evidências
Preencha em STATUS.md ao executar. Modelo:
- Data/hora e ambiente: ...
- Commit/estado do código: ...
- Comando: ...
- Exit code: ...
- Resultado: ... (número de testes obtido, não estimado)
- Casos exercitados e limitações: ...
- Evidência manual: observação, captura ou não executado; registrar qual build.
- Falhas conhecidas, impacto, próximo passo: ...

Classificação: PASSOU, FALHOU, NÃO EXECUTADO, BLOQUEADO. Testes por inspeção não equivalem a execução. Se a GUI não estiver disponível, núcleo headless pode ser entregue como parcial; marcar aceite visual e jornada humana não validados. MVP completo exige partida real verificável; um teste automatizado que simula comandos não prova interface utilizável.

---

## Registro de decisões e riscos

Status inicial: o usuário selecionou a ideia de RPG temporal e pediu MVP C++. Detalhes abaixo foram propostos pelo assistente para tornar a implementação operacional, não aprovados individualmente. O agente deve aplicar como defaults até instrução contrária; não tratar design provisório como fato de mercado.

| ID | Decisão | Motivo e tradeoff |
|---|---|---|
| D01 | Nome provisório Chronos — Ecos do Tempo | Identidade interna; disponibilidade comercial/marca não pesquisada |
| D02 | C++17 + Raylib + CMake | Escopo solo; biblioteca C para gráficos, jogo em C++; versão ainda a verificar |
| D03 | Uma era e mapa pequeno fixo | Elimina geração e história complexas; valida proposta primeiro |
| D04 | FSM com BFS de grid | Autonomia sem IA generativa; navegação pequena previsível |
| D05 | Tick fixo 30 Hz, anel de 301 estados | Rewind de até 10 s, testes determinísticos; medir memória real |
| D06 | Cristais e loops fora dos snapshots | Evita reembolso via rewind; fim de orçamento exige escolha |
| D07 | Pausa paga, retomada grátis, rewind parcial >=1 s, 2× global | Regras claras; aceleração não muda prazos simulados |
| D08 | Poção temporal como único objeto | Intervenção indireta funcional e pequena |
| D09 | Três ciclos, janela pós-morte, novo jogo explícito | Evita loop infinito e permite perder; preserva resgate |
| D10 | Sem recarga de cristais ou desbloqueios no MVP | Valida escassez antes de metaprogressão; apenas conhecimento e saldo persistem entre loops |
| D11 | Cenário e arte provisória originais | Prazo de um dia; acabamento e narrativa detalhada posteriores |
| D12 | Sem infecção, sem missões de taverna, sem inventário no MVP | Não são necessários para testar a mecânica; ficam no roadmap |
| D13 | Sem persistência em disco, telemetria ou publicação | MVP local, menor superfície de risco |
| D14 | Núcleo headless e testes C++ | Diagnóstico mesmo sem janela; GUI ainda exige validação real |

### Registro de novas decisões
Acrescente linhas com ID, data, proposta, alternativa, motivo, impacto, status (proposta/aceita/revertida) e tarefas afetadas. Atualize GDD/arquitetura/README correspondentes; evite duas regras inconciliáveis. Preferências explicitamente aprovadas têm prioridade.

### Riscos
| Risco | Impacto | Mitigação |
|---|---|---|
| Raylib/display indisponível em WSL2 | Não validar jogabilidade visual | Preflight; núcleo headless; solução gráfica autorizada; teste no computador do usuário |
| Rewind não restaura tudo | Bugs de timeline e combate | WorldState completo, teste por campos e replay determinístico |
| Cristais voltam ou duplicam | Exploit elimina estratégia | Session fora do snapshot, débito único, testes E |
| IA trava ou foge para sempre | Partida longa/inconclusiva | BFS, fallback, timeout de progresso e teste de integração |
| Jogador não consegue salvar herói | Mecânica perde significado | Armadilha telegráfica, poção em rota, fixture reproduzível e teste real |
| Vitória fácil ou impossível | Desinteresse/frustração | Calibrar HP/custos/rota após observar runs reais |
| Snapshot cresce demais | Uso de RAM/CPU | Medir em mapa pequeno; evitar texturas, copias pesadas, otimizar depois |
| Desenvolvimento extrapola o dia | MVP incompleto | Corte de escopo visual, checkpoints, construir núcleo antes da arte |
| Sessão da IA termina | Trabalho interrompido | STATUS vivo e commits locais; retomada por prompt |
| Nome ou assets inadequados para lançamento | Risco de marca/licença | Nome provisório, assets próprios; verificação pré-publicação |

### Questões para validação humana após MVP
- Você se sentiu entidade temporal e não mero espectador?
- Em que momento entendeu que o rewind seria útil?
- A poção foi uma intervenção indireta satisfatória?
- A morte gerou vontade de tentar outro ciclo?
- A aceleração vale o custo? A pausa ficou cara/barata?
- Preferência futura: fantasias medievais, eras históricas fictícias ou mitologia original?

---

## Instruções permanentes do agente — Chronos
### Missão
Transforme os documentos deste repositório em um MVP realmente jogável, escrito em C++17 com Raylib e CMake. O jogador controla o fluxo temporal, nunca o movimento ou ataque do herói. Priorize terminar uma partida completa e validar a mecânica, não construir uma arquitetura de RPG genérica.

### Leitura obrigatória ao começar ou retomar
1. README.md; STATUS.md; docs/01-GDD.md; docs/02-ARQUITETURA.md.
2. docs/03-ROADMAP.md; docs/04-PLANO-DE-ACAO.md; docs/05-TESTES.md; docs/06-DECISOES.md.
3. Inspecione arquivos, git status, git log e ferramentas disponíveis.
4. Compare a implementação real com o STATUS.md. Não confie em um checkbox sem evidência.
5. Execute a primeira tarefa não concluída que tenha dependências prontas.

### Autonomia e interação com Flávio
- Execute as tarefas em sequência sem pedir aprovação para cada classe, arquivo, teste ou detalhe visual. Não fique aguardando confirmação depois de cada etapa.
- Escolha defaults do GDD, inclusive parâmetros e placeholders, quando não houver uma preferência explícita. Registre decisões novas que alterem comportamento em docs/06-DECISOES.md.
- Mantenha o usuário informado com mensagens curtas: resultado, evidência, próximo passo e, se relevante, bloqueio. Não confunda mensagens com atualização persistente.
- Peça ao usuário somente: credenciais/acessos indispensáveis, autorização para ações externas/destrutivas, conflito com mudanças dele, decisão que altere o conceito central, ou bloqueio que não possa resolver com alternativas locais seguras. Se uma dependência exige rede ou permissão indisponível, não finja sucesso.
- Não espere aprovação para seguir após um checkpoint técnico aprovado pelos testes. Faça as validações jogáveis que o ambiente permitir, reúna capturas ou roteiro, e solicite feedback humano de uma vez na entrega (ou antecipe se uma escolha de diversão exigir uma decisão). Não declare que alguém jogou se não jogou.
- Não extrapole: termine no MVP e indique tarefas futuras; não implemente V1.1 sem pedido.
- Se a sessão acabar, a documentação e commits devem permitir outro agente continuar. Não prometa persistência de execução que não existe.

### Regras técnicas e de segurança
- C++17 é a linguagem do jogo e dos testes; Raylib é dependência gráfica em C, CMake é ferramenta de build. Sem outra linguagem de gameplay, engine pesada, IA por API, banco, servidor ou scripts obrigatórios de runtime.
- Separe lógica de simulação de render/input. Sem dependência gráfica no núcleo de testes. Sem ponteiros proprietários nos snapshots; prefira dados de valor e recursos gráficos fora do estado.
- Use passo fixo de simulação e IDs estáveis. Restaure estado completo incluindo ticks, IA, RNG, cooldowns, armadilhas, inimigos e itens. O orçamento de cristais e o número de loops ficam fora do rewind.
- Não use atalhos que violem o GDD: invencibilidade, manipulação do herói por teclas, reset de cristais a cada morte, snapshots só de coordenadas, vitória falsa.
- Verifique a disponibilidade do compilador, CMake e Raylib; consulte documentação oficial para instalação/API quando houver incerteza. Escolha e fixe uma versão real da dependência, registre como reproduzir; não invente versões ou flags. Se possível, use instalação local ou dependência fixada e cacheada; evite downloads automáticos inesperados. Nunca use sudo, force push, limpeza destrutiva ou instalador global sem autorização.
- Preserve trabalho existente e arquivos fora do escopo. Se repositório existente estiver sujo, não sobrescreva alterações do usuário; trabalhe de maneira incremental ou peça decisão se houver conflito.
- Use assets originais ou provisórios autorais; se usar assets externos posteriormente, verifique licença e autoria. Não copie jogos, sprites, sons, personagens nem mapas de terceiros.
- Não use dados reais, segredos ou telemetria. Sem deploy, compra, publicação ou push remoto por iniciativa própria.

### Workflow por tarefa
1. Leia critérios da tarefa e defina testes mínimos.
2. Implemente a menor fatia completa que satisfaz o aceite.
3. Compile e rode os testes relevantes; investigue erros sem ocultá-los.
4. Revise o diff; verifique que regras do GDD não foram quebradas.
5. Atualize STATUS.md com tarefa, comandos, resultados reais, riscos, próximo passo; atualize decisões se necessário.
6. Faça commit local por etapa coerente se Git estiver disponível/configurado e não houver conflito. Não configure identidade global sem pedido.
7. Passe à tarefa seguinte automaticamente.

### Política de qualidade
- Use build fora da árvore de código e ignore build/, caches e arquivos locais.
- Não marque tarefa como pronta sem execução verificada. Diferencie teste automatizado, inspeção e teste manual não realizado.
- Falha em teste: corrija e repita. Se uma etapa requer GUI e não houver display, execute testes headless do núcleo, documente a limitação e deixe teste manual pendente; não declare MVP visual validado.
- Sem excesso de abstrações; escopo de hoje é pequeno.
- Antes de finalizar: reexecute compilação e testes de regressão, revise CMake/README, inclua instruções executáveis verificadas, resultado real, limitações, checklist e próximo marco. Deixe Git limpo ou explique por que não.

### Ordem de precedência
Instruções explícitas recentes de Flávio > este AGENTS.md > decisões aprovadas no registro > GDD e arquitetura > backlog. Se duas regras centrais entrarem em conflito, resolva com a menor alteração que preserve a mecânica ou peça esclarecimento. Registre a resolução.

---

## STATUS — Fonte de continuidade do agente
Última atualização: 22/12/2026
Estado: planejamento pronto; implementação não iniciada.
Marco atual: M0
Próxima tarefa: T01 — Preflight e repositório.
Commit atual do jogo: não existe nesta documentação.
Ambiente de desenvolvimento: ainda não inspecionado pelo agente implementador.

### Backlog de execução
Marcar [x] somente com evidência de aceite e commit/estado verificável.
- [ ] T01 Preflight e repositório
- [ ] T02 Build e game loop
- [ ] T03 Tiles e cenário
- [ ] T04 Movimento e colisões
- [ ] T05 FSM
- [ ] T06 Combate e itens nativos
- [ ] T07 Armadilha telegráfica
- [ ] T08 Histórico e rewind
- [ ] T09 Relógio e comandos
- [ ] T10 Contabilidade de cristais
- [ ] T11 Poção temporal
- [ ] T12 Morte, intervenção e reinício
- [ ] T13 Chefe e terminais
- [ ] T14 Interface jogável
- [ ] T15 Regressão e balanceamento
- [ ] T16 Handoff

### Evidências atuais
Nenhuma compilação, teste automatizado, teste manual ou implementação executados no jogo. Documentação de planejamento entregue. Todos os casos de docs/05-TESTES.md estão NÃO EXECUTADOS.

### Atualização obrigatória por tarefa
| Tarefa | Resultado | Evidência (comando/exit code/commit ou observação) | Pendência |
|---|---|---|---|
| T01 | Não iniciada | — | Inspecionar ambiente |

#### Testes
| Suite/casos | Resultado | Evidência |
|---|---|---|
| W/A/C/S/H/E/L | NÃO EXECUTADO | Sem implementação |
| M01–M08 | NÃO EXECUTADO | Sem build jogável |

#### Bloqueios
Nenhum bloqueio de implementação identificado, pois ainda não houve preflight.

#### Diário de checkpoints
- 22/12/2026: documentação inicial escrita. Próximo agente inicia em T01.

### Handoff para próxima sessão
Atualizar este bloco sempre: último marco concluído; primeira tarefa pendente; build e comandos verificados; último commit; alterações não commitadas; decisão pendente; limitações conhecidas. Não apagar falhas históricas: marcar como resolvidas com evidência.
