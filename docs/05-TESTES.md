# Plano de testes, evidências e aceite
Todos os testes aqui são especificações; ainda não foram executados. O agente deve transformar casos do núcleo em testes C++ determinísticos, registrá-los no CTest e conservar os IDs nos nomes/relatórios. Use fixtures pequenas, sem display, e cenários integrados. Testar lógica real, não duplicar a implementação no próprio teste.

## 1. Mundo, IA e combate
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

## 2. Relógio e história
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

## 3. Economia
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

## 4. Sessão, terminais e ciclos
| ID | Cenário e ação | Resultado esperado |
|---|---|---|
| L01 | HP do herói chega a 0 | Decisão de morte; mundo congelado |
| L02 | Morte com saldo e histórico elegíveis; acionar R | Recupera estado vivo, mesmo loop, custo 3 |
| L03 | Aceitar morte no ciclo 1 ou 2 | Novo mundo, ciclo incrementado, saldo preservado |
| L04 | Após reset tentar rewind | Sem histórico anterior; rejeitado |
| L05 | Aceitar terceira morte | Derrota definitiva, nenhuma ação temporal |
| L06 | Chefe morto com herói vivo / ambos mortos mesmo tick | Vitória no primeiro; decisão de morte no segundo |
| L07 | Novo jogo após terminal | Saldo 10, loop 1, mapa inicial e histórico do tick 0 |

## 5. QA manual e testes de partida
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

## 6. Matriz de entrega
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

## 7. Relatório de evidências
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
