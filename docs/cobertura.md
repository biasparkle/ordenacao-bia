# Relatório de Cobertura de Código (`gcov`)

Comando executado: `make coverage`

## Percentual de Cobertura por Arquivo

| Arquivo | Linhas Executadas | Total de Linhas | Cobertura |
| :--- | :---: | :---: | :---: |
| `src/basicos/bubble.c` | 18 | 18 | 100.00% |
| `src/basicos/selection.c` | 17 | 17 | 100.00% |
| `src/basicos/insertion.c` | 14 | 14 | 100.00% |
| `src/avancados/merge.c` | 31 | 33 | 93.94% |
| `src/avancados/quick.c` | 30 | 30 | 100.00% |
| `src/avancados/heap.c` | 31 | 31 | 100.00% |
| **Total Geral** | **141** | **143** | **98.60%** |

## Análise dos Resultados

A cobertura total atingiu **98,60%**, superando amplamente a meta mínima exigida de 70%. Cinco dos seis algoritmos obtiveram 100% de cobertura graças à suíte de testes que exercita vetores aleatórios, ordenados, invertidos, com elementos repetidos, negativos, unitários e vazios (`n = 0`).

As únicas duas linhas não executadas (`#####` em `docs/gcov/merge.c.gcov`) correspondem ao bloco de tratamento de falha de alocação dinâmica (`if (aux == NULL)`), que só é acionado em situações extremas de esgotamento de memória RAM do sistema operacional.
