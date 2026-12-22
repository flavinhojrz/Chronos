# Instruções permanentes do agente — Chronos
## Missão
Transforme os documentos deste repositório em um MVP realmente jogável, escrito em C++17 com Raylib e CMake. O jogador controla o fluxo temporal, nunca o movimento ou ataque do herói. Priorize terminar uma partida completa e validar a mecânica, não construir uma arquitetura de RPG genérica.

## Leitura obrigatória ao começar ou retomar
1. README.md; STATUS.md; docs/01-GDD.md; docs/02-ARQUITETURA.md.
2. docs/03-ROADMAP.md; docs/04-PLANO-DE-ACAO.md; docs/05-TESTES.md; docs/06-DECISOES.md.
3. Inspecione arquivos, git status, git log e ferramentas disponíveis.
4. Compare a implementação real com o STATUS.md. Não confie em um checkbox sem evidência.
5. Execute a primeira tarefa não concluída que tenha dependências prontas.

## Autonomia e interação com Flávio
- Execute as tarefas em sequência sem pedir aprovação para cada classe, arquivo, teste ou detalhe visual. Não fique aguardando confirmação depois de cada etapa.
- Escolha defaults do GDD, inclusive parâmetros e placeholders, quando não houver uma preferência explícita. Registre decisões novas que alterem comportamento em docs/06-DECISOES.md.
- Mantenha o usuário informado com mensagens curtas: resultado, evidência, próximo passo e, se relevante, bloqueio. Não confunda mensagens com atualização persistente.
- Peça ao usuário somente: credenciais/acessos indispensáveis, autorização para ações externas/destrutivas, conflito com mudanças dele, decisão que altere o conceito central, ou bloqueio que não possa resolver com alternativas locais seguras. Se uma dependência exige rede ou permissão indisponível, não finja sucesso.
- Não espere aprovação para seguir após um checkpoint técnico aprovado pelos testes. Faça as validações jogáveis que o ambiente permitir, reúna capturas ou roteiro, e solicite feedback humano de uma vez na entrega (ou antecipe se uma escolha de diversão exigir uma decisão). Não declare que alguém jogou se não jogou.
- Não extrapole: termine no MVP e indique tarefas futuras; não implemente V1.1 sem pedido.
- Se a sessão acabar, a documentação e commits devem permitir outro agente continuar. Não prometa persistência de execução que não existe.

## Regras técnicas e de segurança
- C++17 é a linguagem do jogo e dos testes; Raylib é dependência gráfica em C, CMake é ferramenta de build. Sem outra linguagem de gameplay, engine pesada, IA por API, banco, servidor ou scripts obrigatórios de runtime.
- Separe lógica de simulação de render/input. Sem dependência gráfica no núcleo de testes. Sem ponteiros proprietários nos snapshots; prefira dados de valor e recursos gráficos fora do estado.
- Use passo fixo de simulação e IDs estáveis. Restaure estado completo incluindo ticks, IA, RNG, cooldowns, armadilhas, inimigos e itens. O orçamento de cristais e o número de loops ficam fora do rewind.
- Não use atalhos que violem o GDD: invencibilidade, manipulação do herói por teclas, reset de cristais a cada morte, snapshots só de coordenadas, vitória falsa.
- Verifique a disponibilidade do compilador, CMake e Raylib; consulte documentação oficial para instalação/API quando houver incerteza. Escolha e fixe uma versão real da dependência, registre como reproduzir; não invente versões ou flags. Se possível, use instalação local ou dependência fixada e cacheada; evite downloads automáticos inesperados. Nunca use sudo, force push, limpeza destrutiva ou instalador global sem autorização.
- Preserve trabalho existente e arquivos fora do escopo. Se repositório existente estiver sujo, não sobrescreva alterações do usuário; trabalhe de maneira incremental ou peça decisão se houver conflito.
- Use assets originais ou provisórios autorais; se usar assets externos posteriormente, verifique licença e autoria. Não copie jogos, sprites, sons, personagens nem mapas de terceiros.
- Não use dados reais, segredos ou telemetria. Sem deploy, compra, publicação ou push remoto por iniciativa própria.

## Workflow por tarefa
1. Leia critérios da tarefa e defina testes mínimos.
2. Implemente a menor fatia completa que satisfaz o aceite.
3. Compile e rode os testes relevantes; investigue erros sem ocultá-los.
4. Revise o diff; verifique que regras do GDD não foram quebradas.
5. Atualize STATUS.md com tarefa, comandos, resultados reais, riscos, próximo passo; atualize decisões se necessário.
6. Faça commit local por etapa coerente se Git estiver disponível/configurado e não houver conflito. Não configure identidade global sem pedido.
7. Passe à tarefa seguinte automaticamente.

## Política de qualidade
- Use build fora da árvore de código e ignore build/, caches e arquivos locais.
- Não marque tarefa como pronta sem execução verificada. Diferencie teste automatizado, inspeção e teste manual não realizado.
- Falha em teste: corrija e repita. Se uma etapa requer GUI e não houver display, execute testes headless do núcleo, documente a limitação e deixe teste manual pendente; não declare MVP visual validado.
- Sem excesso de abstrações; escopo de hoje é pequeno.
- Antes de finalizar: reexecute compilação e testes de regressão, revise CMake/README, inclua instruções executáveis verificadas, resultado real, limitações, checklist e próximo marco. Deixe Git limpo ou explique por que não.

## Ordem de precedência
Instruções explícitas recentes de Flávio > este AGENTS.md > decisões aprovadas no registro > GDD e arquitetura > backlog. Se duas regras centrais entrarem em conflito, resolva com a menor alteração que preserve a mecânica ou peça esclarecimento. Registre a resolução.
