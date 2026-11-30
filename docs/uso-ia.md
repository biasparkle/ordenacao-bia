# Uso de Ferramentas de IA no Projeto

## Ferramentas Utilizadas
- [ ] ChatGPT
- [ ] GitHub Copilot
- [x] Claude
- [ ] Gemini
- [ ] Outra: _______________

## Como Usei (exemplos reais)

Fiz o trabalho sozinha, mas pedi para a IA me ajudar com o estudo e a organização: pedi para ela ler o enunciado e os capítulos do livro e montar um guia de estudo e um plano de desenvolvimento somente com instruções e explicação, sem gerar nenhum código pronto.

| Prompt / Solicitação (resumo) | O que a IA gerou | O que adaptei/validei |
|----------------------|------------------|-----------------------|
| Ler o enunciado e os capítulos 8.1, 8.2 e 9 e explicar o que precisa ser feito | Resumo dos requisitos, da estrutura obrigatória e da rubrica | Segui o roteiro de estudo e ativei o WSL, porém deu erro no meu PC e nao consegui abrir |
| Montar um plano de desenvolvimento detalhado, sem código | Plano em etapas: explicação de cada algoritmo em passos, regras de contagem, ferramentas, benchmark e documentação | Plano inicialmente pensado para o WLS/VSCODE precisei adaptar para o GitHub CODESPACES |
| O WSL não abria no meu PC. Perguntei se os comandos de instalação do WSL funcionam no GitHub online e pedi para adaptar o guia e o plano para o GitHub Codespaces | Explicação de como o Codespaces substitui o WSL e versões do guia e do PLAN.md adaptadas (repositório criado no site, pasta `/workspaces/ordenacao-bia`, sem `gh auth login` e sem `gh repo create`). Não gerou código dos algoritmos | Instalei as ferramentas e testei os comandos |
| Como criar o `.gitignore`, os cabeçalhos (`metricas.h`, `algoritmos.h`), o `Makefile` e o `README.md` no Codespace | Comandos de terminal para abrir arquivos no editor, estrutura das structs/protótipos, regras de TAB no Makefile e modelo do README inicial | Conferi os 6 protótipos, a proteção `#ifndef` e a indentação com TABs do Makefile comparando com o PLAN.md |
| Como implementar o Bubble Sort com parada antecipada (`bubble.c`), a estrutura de execução com `clock()` (`main.c`), os testes automatizados (`test_basic.c`) e o alvo `test` no `Makefile` | Código base do Bubble Sort com `bool trocou`, estrutura do `main.c` com ponteiros de função, suíte de 7 casos de teste e alvo `test` no `Makefile` | Compilei com `-Wall -Wextra -Werror`, validei que `{5, 1, 4, 2, 8}` gerou exatamente 9 comparações e 4 trocas e confirmei todos os testes com `make test` |
| Como implementar o Selection Sort (`selection.c`) evitando troca desnecessária quando `menor == i` e onde inserir os casos de teste no `main.c` e `test_basic.c` | Código do Selection Sort com verificação `if (menor != i)` e indicação exata das linhas para registrar o algoritmo no `main.c` e no `test_basic.c` | Ao revisar o `test_basic.c`, notei que havia adicionado o bloco `v3` das métricas, mas faltava chamar `testaAlgoritmo("selection", selectionSort)` no `main`; corrigi o trecho, rodei `make test` e validei os 17 casos (incluindo 10 comparações e 2 trocas em `{5,1,4,2,8}`) |
| Como implementar o Insertion Sort (`insertion.c`) contando a comparação de parada do laço `while`, integrar nos testes (`test_basic.c`) e ajustar a indentação no editor | Código do Insertion Sort com `m->comparacoes++` antes do `if` e `break`, atualização do `Makefile`/`main.c`/`test_basic.c` e atalho de formatação no VS Code | Compilei os três algoritmos básicos do zero com `make clean && make && make test`, validei as 7 comparações e 4 movimentações do Insertion em `{5,1,4,2,8}` e confirmei que todos os 25 testes passaram sem warnings |
| Como estruturar o Merge Sort (`merge.c`) com vetor auxiliar dinâmico, definir o critério de contagem de movimentações e verificar possíveis falhas de implementação | Estrutura de referência do Merge Sort recursivo (`malloc`/`free`, `<=` para estabilidade e contagem na cópia de retorno para `v`), integração no `Makefile`/`main.c`/`test_basic.c` e revisão de armadilhas comuns | Implementei e revisei os arquivos, rodei `make test` e validei todos os casos de teste e métricas exatas (8 comparações e 12 movimentações em `{5,1,4,2,8}` e 7/12 em `{1,2,3,4,5}`) |
| Como estruturar o Quick Sort (`quick.c`) usando pivô do meio e partição de Lomuto, e dúvida sobre aspas na lista de funções no `main.c` | Estrutura de referência do Quick Sort com comentário obrigatório sobre o pivô do meio, integração no `Makefile`/`main.c`/`test_basic.c` e explicação da diferença entre strings em `nomes[]` e ponteiros de função em `funcoes[]` | Implementei e revisei os arquivos, conferi que `mergeSort` em `funcoes[]` estava sem aspas (enquanto `nomes[]` usa strings), rodei `make test` e validei os 43 testes (6 comparações e 8 trocas em `{5,1,4,2,8}` e `{1,2,3,4,5}`) |
| Como estruturar o Heap Sort (`heap.c`) com construção de heap máximo e `heapify` recursivo, e como deixar as mensagens de commit mais descritivas | Estrutura de referência do Heap Sort com índices `2*i + 1` e `2*i + 2`, integração no `Makefile`/`main.c`/`test_basic.c` e padrão de mensagens diretas de commit | Implementei e revisei os arquivos, executei `make clean && make && make test` validando os 52 testes dos 6 algoritmos sem warnings (incluindo 12 comparações e 10 trocas do Heap em `{5,1,4,2,8}` e `{1,2,3,4,5}`) |
| Como configurar o alvo `coverage` no `Makefile` para evitar prefixos do GCC 11+ nos arquivos `.gcda`/`.gcno` e montar o `docs/cobertura.md` | Ajuste no `Makefile` para compilar objetos `.o` individuais com `--coverage` após `make clean` e estrutura de tabela para `docs/cobertura.md` | Implementei o alvo `coverage`, validei a cobertura total de 98,60% (141/143 linhas) e expliquei que as 2 linhas não cobertas em `merge.c` são o tratamento de erro `aux == NULL` |
| Como vincular os commits antigos do repositório ao perfil `biasparkle` no GitHub após constatar (com revisão de um colega) que estavam com outro e-mail acadêmico | Comandos `git config --global` para definir nome e e-mail do GitHub e `git filter-branch` com `git push --force` para reescrever o autor dos commits anteriores | Atualizei o `user.name` e `user.email`, reescrevi o histórico local e conferi no GitHub que todos os commits passaram a aparecer vinculados ao perfil `biasparkle` |
| Como configurar o alvo `profile` (`gprof`) no `Makefile`, interpretar o *flat profile* em `docs/perfil.md` e corrigir a execução incompleta dos algoritmos no `main.c` | Configuração do alvo `profile` com `-O0 -g -pg` e `N ?= 30000`, estrutura do `docs/perfil.md` e identificação de que `total_algs` ainda estava igual a `5` no `main.c` | Alterei `total_algs` de `5` para `6` no `src/main.c` para executar também o `heapSort`, re-executei `make profile` e atualizei `docs/perfil_bruto.txt` e `docs/perfil.md` |
| Como configurar o alvo `cppcheck` no `Makefile`, corrigir o aviso de possível ponteiro nulo em `tests/test_basic.c` e documentar os apontamentos em `docs/cppcheck.md` | Comando `cppcheck` com `--enable=warning,style,performance,portability`, proteção `if (v == NULL \|\| n <= 0)` nas funções auxiliares de teste e modelo do relatório `docs/cppcheck.md` | Adicionei as verificações de ponteiro nulo em `somaVetor` e `verifica`, fechei as chaves `}` que haviam ficado abertas após a edição inicial, re-executei `make test && make cppcheck` confirmando zero erros ou warnings e justifiquei a manutenção da assinatura padrão `argv` do C11 |








## Validação & Domínio
- [ ] Compilei e rodei todo código gerado ou sugerido
- [ ] Consigo explicar o funcionamento de cada algoritmo em 2 minutos
- [ ] Não submeti blocos inteiros sem revisão linha a linha

## Reflexão Final (3-5 linhas)
_(escrever no final, com suas palavras: onde a IA ajudou, onde atrapalhou, e o que você aprendeu conferindo as respostas)_
