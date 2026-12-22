# GDD — Game Design Document
Versão 0.1 | MVP experimental | nome provisório: Chronos — Ecos do Tempo

## 1. Visão e identidade
**Pitch:** Um herói entra em um reino amaldiçoado. Você é a entidade que controla o tempo. Ele escolhe o próprio caminho e você só pode intervir consumindo a energia que mantém o mundo funcionando.

**Fantasia do jogador:** observar o futuro acontecer, antecipar um desastre, mudar uma pequena circunstância e ver uma história diferente. O jogador não é um comandante dando ordens, mas uma presença invisível. O herói precisa parecer ter intenção, mesmo que a IA seja determinística.

- Gênero: RPG 2D top-down de observação e estratégia temporal; elementos roguelike.
- Plataforma MVP: desktop Linux/WSL2 com suporte gráfico disponível; portabilidade futura para Windows.
- Público: quem aprecia estratégia, RPGs, experimentação e narrativa emergente.
- Partida-alvo: 3–6 minutos de tempo real, com variação conforme intervenções. É uma meta de design, não um resultado medido.
- Idioma MVP: português brasileiro.
- Direção visual: pixel art estilizada em tiles lógicos 16×16; provisoriamente formas e sprites simples originais; escala inteira na janela.

### Pilares
1. **Autonomia:** o herói explora, combate, recua e descansa sem comandos diretos.
2. **Consequência:** toda intervenção exige recurso; escolhas não podem ser desfeitas gratuitamente.
3. **Legibilidade:** o jogador entende o perigo e por que o herói tomou uma decisão.
4. **Experimentação:** rewind muda o contexto; repetir o mesmo estado sem interferência tende ao mesmo resultado.

## 2. Narrativa e cenário
O guardião do tempo desperta em um pequeno reino interrompido pela Maldição do Relógio. Um viajante parte de um santuário para destruir o guardião da maldição. A entidade não fala diretamente com ele; só consegue alterar o fluxo temporal ou tocar objetos enquanto tudo está imóvel.

MVP: uma única era e um mapa compacto. Não há diálogos, história ramificada, mundo aberto nem múltiplas cidades implementados. A jornada simula a passagem da segurança ao perigo.

| Zona | Objetivo | Elementos |
|---|---|---|
| Santuário | Começo seguro e recuperação | Spawn, ponto de descanso |
| Caminho | Mostrar descoberta e ameaça | Árvore/rocha, poção, inimigo simples |
| Ruínas | Exigir observação e intervenção | Corredor, armadilha pulsante, cobertura |
| Câmara | Clímax | Chefe, espaço de fuga |

Mapa inicial sugerido: 32×20 tiles, escala gráfica 2–3× conforme janela, HUD separado. O agente pode ajustar dimensões para caber com legibilidade. Rota principal conectada com pequenos desvios e ao menos um ponto de fuga utilizável; sem geração procedural no MVP. Faça uma rota em grade e verifique que é navegável.

## 3. Ciclo de uma partida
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

## 4. Controles e intervenções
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

## 5. Economia e persistência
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

## 6. Herói, inimigos e combate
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

## 7. Interface e feedback
Layout: mapa à esquerda/centro; faixa lateral ou inferior com HP do herói, cristais atuais, estado/objetivo do herói, ciclo 1/3, velocidade e botões/teclas. Linha temporal indica histórico restante em segundos (máximo 10) e disponibilidade de rewind. Mostrar pausa com tintura leve e texto; não esconder mapa. Mostrar apenas instruções úteis. Estados de tela: título/começar, partida, decisão de morte, vitória, derrota.

Ações inválidas mostram motivo breve (cristais insuficientes, histórico insuficiente, tile inválido). Sinalize armadilha por cor e forma/ícone, HP e inimigo-alvo legíveis; controles devem funcionar por teclado e botão quando aplicável. Para poção, destaque válido/inválido no mapa e mostre custo. Alerta de vida crítica e feedback distinto de rewind. Áudio é opcional; não bloquear o MVP se indisponível.

## 8. Futuro (fora do MVP)
- Reino com taverna, missões, dungeon e herói com personalidade.
- Rewind seletivo, ecos temporais, objetos variados e progressão por loops.
- Eventos persistentes entre eras e desbloqueio de poderes.
- Inventário, equipamento, decisões morais, diário emergente.
- Pixel art original, trilha própria, configurações e acessibilidade ampliada.
