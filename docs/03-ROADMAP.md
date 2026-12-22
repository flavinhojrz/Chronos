# Roadmaps do produto e da engenharia

## 1. Meta de hoje: MVP 0.1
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

### Regras de corte de escopo
Se tempo for curto, nesta ordem: descartar áudio, animações decorativas, efeitos de transição sofisticados, fontes externas, complexidade de mapa, variedade de inimigos e acabamento de menu. Não cortar o controle temporal, orçamento finito, autonomia, reinício de morte, objeto temporal ou condição de vitória. Se um item obrigatório não for possível hoje, declarar que o MVP não está completo, mostrar o que funciona e deixar tarefa de retomada precisa.

## 2. V0.2 — Polimento do protótipo (1–3 dias estimados)
Pré-requisito: 0.1 jogável, rewind validado e feedback humano.
- Ajuste de velocidade, custos, HP e duração de partida com sessões observadas.
- Animações simples de herói/inimigos e armadilha, áudio original/licenciado; clareza dos ataques e eventos.
- UI com navegação por teclado, opção de escala, volume e contraste.
- Pacote Linux e teste Windows, se houver ambiente real.
- Medir FPS, memória do histórico, falhas e taxa de sucesso em testes; registrar máquina/semente e amostra.

Gate: usuário consegue compreender e vencer sem explicação do desenvolvedor; não há bugs de rewind abertos bloqueantes.

## 3. V0.3 — Identidade roguelike (aproximadamente 1–2 semanas)
- Novos poderes desbloqueáveis por feitos e loops; definir metaprogressão sem farm infinito.
- Três layouts originais ou variações controladas por seed; replay de seed para depurar.
- Variedade de inimigos/armadilhas, itens temporais e escolhas estratégicas.
- Diário de eventos por partida e tutorial integrado.
- Persistência local de desbloqueios com versão explícita de esquema, caso necessária.
Gate: pelo menos duas estratégias distintas, decisões de gasto relevantes em múltiplas runs.

## 4. V0.4 — RPG emergente (aproximadamente 2–4 semanas)
- Vila e taverna, missões simples, dungeon e descanso.
- Personalidade do herói parametrizada (coragem, prudência, curiosidade) e intenções legíveis.
- Progressão do herói, atributos/equipamentos mínimos e eventos de história.
- Reavaliar snapshot de todos os novos dados e invariantes temporais.
Gate: comportamentos distintos do herói geram jornadas compreensíveis, sem necessidade de controlar manualmente.

## 5. V1.0 — Vertical slice / lançamento futuro
- Uma campanha curta coesa, identidade visual original, música licenciada ou própria, acessibilidade e menus completos.
- Distribuição desktop, revisão de licenças, relatórios de crash locais, testes de instalação em plataformas suportadas.
- Feedback de jogadores externos, ajustes de balanceamento e estabilidade.
Prazo será estimado após V0.3; não há compromisso nem escopo comercial fechado.

## 6. Indicadores de qualidade
Não medir diversão só pelo FPS. Em sessões reais de teste, registrar se a pessoa entendeu o papel de entidade, a razão do dano, a utilidade do rewind, e se quis tentar outra run. Coletar duração, intervenções, cristais restantes, mortes e resultado manualmente (sem telemetria externa no MVP).
