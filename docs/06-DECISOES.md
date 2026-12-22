# Registro de decisões e riscos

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

## Registro de novas decisões
Acrescente linhas com ID, data, proposta, alternativa, motivo, impacto, status (proposta/aceita/revertida) e tarefas afetadas. Atualize GDD/arquitetura/README correspondentes; evite duas regras inconciliáveis. Preferências explicitamente aprovadas têm prioridade.

| ID | Data | Proposta | Motivo e impacto | Status | Tarefas |
|---|---|---|---|---|---|
| D15 | 22/12/2026 | Fallback `Makefile` para build headless sem `cmake` | `cmake` ausente no ambiente inicial; permite compilar e testar 100% do núcleo e testes sem alterar o `CMakeLists.txt` oficial | aceita | T02, T15 |
| D16 | 22/12/2026 | Inimigos não entram em tiles de `Sanctuary` e perdem aggro ao atingir `leashRange` | Garante que o santuário seja zona segura real e evita perseguição infinita na borda do alcance | aceita | T05, T06 |

## Riscos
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

## Questões para validação humana após MVP
- Você se sentiu entidade temporal e não mero espectador?
- Em que momento entendeu que o rewind seria útil?
- A poção foi uma intervenção indireta satisfatória?
- A morte gerou vontade de tentar outro ciclo?
- A aceleração vale o custo? A pausa ficou cara/barata?
- Preferência futura: fantasias medievais, eras históricas fictícias ou mitologia original?
