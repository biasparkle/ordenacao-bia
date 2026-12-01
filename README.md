# ordenacao-bia
avaliação_p3_aeed
# Trabalho Prático de Ordenação em C

**Integrante:** ANA BEATRIZ BEZERRA DE JESUS

Este projeto implementa e compara seis algoritmos clássicos de ordenação em C (Bubble, Selection, Insertion, Merge, Quick e Heap Sort), contabilizando métricas de comparações, trocas e tempo de execução.

## Como compilar
## Requisitos

* Compilador **GCC** com suporte a **C11**
* **GNU Make**
* Ferramentas de qualidade e diagnóstico (opcionais para execução padrão, usadas nos relatórios): **`gcov`**, **`gprof`** e **`cppcheck`**

## Como Compilar e Executar

### Programa Principal (`sort_main`)
Compila com `-std=c11 -O2 -Wall -Wextra -Werror` (**zero warnings**):

    make
    ./sort_main 10000
    ./sort_main 10000 quick

### Alvos Disponíveis no `Makefile`

| Comando | Descrição |
| :--- | :--- |
| `make` (ou `make all`) | Compila o executável principal `sort_main`. |
| `make test` | Compila e executa a suíte de 52 testes automatizados (`test_basic`). |
| `make bench` | Executa o benchmark experimental completo e gera `docs/resultados.csv`. |
| `make coverage` | Mede a cobertura de código dos testes com `gcov` e salva em `docs/gcov/`. |
| `make profile` | Executa o *profiling* de desempenho com `gprof` e gera `docs/perfil_bruto.txt`. |
| `make cppcheck` | Executa a análise estática do código-fonte e gera `docs/cppcheck_bruto.txt`. |
| `make clean` | Remove arquivos objeto (`.o`), binários e arquivos temporários de diagnóstico. |

## Estrutura de Pastas

    .
    ├── src/
    │   ├── metricas.h          # Struct Metricas (comparacoes e trocas)
    │   ├── algoritmos.h        # Protótipos unificados dos 6 algoritmos
    │   ├── basicos/            # bubble.c, selection.c, insertion.c
    │   ├── avancados/          # merge.c, quick.c, heap.c
    │   ├── main.c              # Execução individual ou comparativa via CLI
    │   └── bench.c             # Benchmark automatizado (média de 5 repetições)
    ├── tests/
    │   └── test_basic.c        # Testes unitários e verificação de métricas exatas
    ├── docs/
    │   ├── resultados.csv      # Dados brutos do benchmark (82 linhas)
    │   ├── analise.md          # Análise experimental, tabelas e teoria vs. prática
    │   ├── cobertura.md        # Relatório de cobertura com gcov (98,60%)
    │   ├── perfil.md           # Relatório de profiling com gprof
    │   ├── cppcheck.md         # Relatório de análise estática com cppcheck
    │   ├── uso-ia.md           # Registro transparente e reflexão sobre o uso de IA
    │   └── gcov/               # Arquivos .gcov gerados pela cobertura
    ├── Makefile
    └── README.md

## Documentação e Relatórios

* [Análise Experimental e Discussão Teórica](docs/analise.md)
* [Dados Brutos do Benchmark (CSV)](docs/resultados.csv)
* [Relatório de Cobertura de Código (`gcov`)](docs/cobertura.md)
* [Relatório de Profiling (`gprof`)](docs/perfil.md)
* [Relatório de Análise Estática (`cppcheck`)](docs/cppcheck.md)
* [Registro e Reflexão sobre Uso de IA](docs/uso-ia.md)

## Vídeo de Apresentação

* **Link do vídeo:** https://youtu.be/VJAQdtltXSo

---

**Autora:** Ana Beatriz B. de Jesus (`biasparkle`)
