# Plano de ação executável por agente
Esta é a fila operacional. Cada tarefa precisa de evidência, não apenas código escrito. IDs são estáveis e referenciados em STATUS.md. A IA deve seguir a ordem por dependência, implementando/validando/registrando sem esperar aprovação intermediária.

## M0 — Fundação
### T01 — Preflight e repositório (dep.: nenhuma)
- Inspecionar ambiente e Git; identificar compilador, CMake, Raylib, display, versões e restrições.
- Inicializar Git se pasta nova; criar .gitignore e estrutura mínima; evitar sobrescrever arquivos do usuário.
- Definir forma reproduzível de resolver Raylib após verificar documentação/disponibilidade; pin de versão real. Se dependência faltar, implementar núcleo headless enquanto resolve; pedir autorização apenas se instalação/rede exigir.
- Aceite: STATUS.md contém comandos e versões realmente constatados; build planejado e restrições conhecidas.

### T02 — Build e game loop (dep.: T01)
- Configurar targets CMake núcleo, app e testes; opção headless; smoke test do núcleo.
- Abrir janela e renderizar protótipo mínimo; input de sair; clamp delta/passo fixo inicialmente vazio.
- Aceite: configure/build/CTest passam; janela abre se display presente. Registrar manual pendente se não houver display.

## M1 — Mundo
### T03 — Tiles e cenário (dep.: T02)
- Implementar TileMap, limites, tipos de tiles (piso, parede, santuário, armadilha, spawn), cenário determinístico.
- Desenhar mapa e objetos provisórios originais. Layout compatível com HUD e mouse.
- Verificar conectividade das zonas e pontos de descanso, saída e chefe.
- Aceite: teste de grid e coordenadas fora do mapa; teste de caminho entre principais zonas.

### T04 — Movimento e colisões (dep.: T03)
- Dados mínimos do herói; deslocamento por rota em unidades de mundo; wall/bounds collision, chegada a waypoint.
- Implementar BFS 4-direções ou garantia equivalente de rota e fuga.
- Aceite: herói não passa por parede, alcança destino, rota impossível é tratada, movimento não depende do FPS.

## M2 — Herói autônomo
### T05 — FSM (dep.: T04)
- Criar estados e intenção; rota de exploração, recuo e descanso; selecionar destino determinístico.
- Expor estado/objetivo do herói ao HUD mínimo e logs de debug.
- Aceite: caminha por conta própria ao objetivo; testes de transição e fallback sem travamento; nenhuma tecla altera diretamente herói.

## M3 — Ameaças
### T06 — Combate e itens nativos (dep.: T05)
- Inimigos, agressão/cooldown, seleção de alvo, aproximação, HP, dano, morte.
- Implementar poção nativa, recuperação e recuo. Manter IDs estáveis e timers reversíveis.
- Aceite: combate automático reproduzível, dano no cooldown correto, HP clamp, consumo único, fuga e descanso testados.

### T07 — Armadilha telegráfica (dep.: T06)
- Fases temporizadas aviso/ativa/inativa; dano uma vez por entidade por pulso; apresentação legível.
- Cenário de teste em corredor, com chegada do herói ao perigo.
- Aceite: dano somente na fase ativa, sem dano cumulativo indevido por frame; aviso visível; morte exercitável.

## M4 — Tempo
### T08 — Histórico e rewind (dep.: T07)
- WorldState completo, buffer com 301 registros, snapshot inicial e de cada tick.
- Restaurar até 300 ticks, descartar futuro, não atravessar ciclos, limpar acumulador.
- Testar restauração de HP, posição, cooldown, target, itens, armadilhas, IDs e RNG (se utilizado); comparar reprodução sem mudanças.
- Aceite: testes H01–H05, H08 de docs/05-TESTES.md e sem referências inválidas.

### T09 — Relógio e comandos (dep.: T08)
- Integrar normal, pausa e 2×; leitura de tecla por borda; respeito às telas.
- Proibir ticks durante pausa/morte e normalizar modo após rewind.
- Aceite: testes S01–S04 e H07; sem avanço nem custo por tecla mantida.

## M5 — Economia
### T10 — Contabilidade de cristais (dep.: T09)
- Formalizar Session com saldo inicial, custos e validação de comandos; separar WorldState reversível.
- Rejeitar ações sem saldo/histórico, sem débito; não permitir recuperação temporal do saldo.
- Aceite: testes E01–E05; exemplo do documento de arquitetura reproduzido.

### T11 — Poção temporal (dep.: T10)
- Mouse transforma coordenada de tela em tile; destacar local válido; inserir durante pausa paga por dois cristais, no máximo uma ativa.
- Verificar tile transitável, desocupado, seguro e caminho. Atualizar snapshot do tick atual; testar consumo e reversão.
- Aceite: E06–E08 e H06; HUD exibe motivo em ação inválida; herói pode escolher pegar auxílio.

## M6 — Loops
### T12 — Morte, intervenção e reinício (dep.: T11)
- Tela de decisão, rewind elegível ou aceitar morte.
- Reset de mundo e buffer, manter saldo, incrementar loop; derrota na terceira morte aceita.
- Aceite: L01–L05 e L07; nenhuma ação temporal atravessa ciclos; novo jogo é explícito.

## M7 — Partida completa
### T13 — Chefe e condições terminais (dep.: T12)
- Guardião, arena, combate e condição vitória com herói vivo; morte simultânea tem precedência.
- Preparar cenário de QA em que uma intervenção evita morte; calibrar cenário principal sem trap inevitável.
- Aceite: vitória alcançável; derrota reproduzível; testes L06 e M01–M03 quando display disponível.

### T14 — Interface jogável (dep.: T13)
- Tela inicial simples, indicador vida/cristais/ciclo/estado/velocidade, histórico, ajuda contextual, botões/atalhos.
- Tela morte, vitória e derrota; mensagens para inválidos e cursor de poção, sinais de armadilha.
- Aceite: M04–M08; o jogo comunica regras sem depender deste PDF/doc; verificar janela em resolução real.

## M8 — Entrega
### T15 — Regressão e balanceamento (dep.: T14)
- Rodar todas as suítes, Debug e se possível Release, warnings e sanitizers opcionais.
- Executar cenários de QA, ao menos uma rota sem intervenção e uma com intervenção; anotar resultado real. Corrigir bloqueantes, medir sem gastar tempo em polimento.
- Se não houver display, usar simulação de comandos headless e documentar o que falta.
- Aceite: checklist de docs/05-TESTES.md preenchido com resultados; nenhuma regressão bloqueante conhecida omitida.

### T16 — Handoff (dep.: T15)
- Atualizar README com instalação/build/execução real, controles e dependências; STATUS.md com resultados; registrar decisões, commits e limitações.
- Deixar artefato/binário local quando possível (não versionar build); opcionalmente capturas de jogo se ambiente permitir.
- Revisar Git e entregar resumo: o que feito, evidência, como rodar, pendências e recomendação do próximo marco.
- Aceite: outro agente ou Flávio conseguem retomar e rodar sem referência a uma conversa externa.

## Fluxo para bloqueio
1. Registre comando e erro exato.
2. Faça diagnóstico com arquivos/logs/doc oficial; tente alternativas seguras e relevantes.
3. Se tarefa puder ser desacoplada (GUI sem display, por exemplo), prossiga com núcleo e testes. Marque dependente pendente.
4. Se faltar autorização, apresente UMA pergunta objetiva com opções e recomendação; continue outras tarefas independentes.
5. Se acabar a janela do dia, preserve último build estável e evidência; indique a primeira tarefa pendente e como retomar. Não marque entrega incompleta como sucesso.

## Prompt de retomada de outra IA
> Leia AGENTS.md, README.md, STATUS.md e documentos referenciados. Inspecione o Git, verifique as evidências e retome a primeira tarefa incompleta do plano. Não reimplemente o que foi validado. Atualize STATUS e commits a cada etapa, resolva problemas com autonomia dentro do escopo e finalize com build, testes e instruções reais.
