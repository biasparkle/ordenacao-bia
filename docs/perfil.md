# Relatório de Profiling (`gprof`)

Comando executado: `make profile` (`./sort_profile 30000` sem otimização `-O0`)

## Funções Mais Custosas (*Flat Profile*)

| Função | % Tempo (`% time`) | Tempo Próprio (`self s`) | Chamadas (`calls`) |
| :--- | :---: | :---: | :---: |
| `bubbleSort` | 41.21% | 1.43 s | 1 |
| `selectionSort` | 27.95% | 0.97 s | 1 |
| `insertionSort` | 21.04% | 0.73 s | 1 |
| `troca` (Bubble Sort) | 9.51% | 0.33 s | 225.073.543 |
| `intercala` (Merge Sort) | 0.29% | 0.01 s | 29.999 |
| `heapify` (Heap Sort) | 0.00% | 0.00 s | 44.999 |
| `particiona` (Quick Sort) | 0.00% | 0.00 s | 19.990 |

## Conclusão e Comparação com a Teoria

Os resultados do *profiling* confirmam diretamente a análise assintótica vista em teoria:

* **Domínio dos algoritmos quadráticos $O(n^2)$:** Juntos, `bubbleSort` (41,21% + 9,51% nas suas 225 milhões de chamadas a `troca`, totalizando **50,72%** do tempo), `selectionSort` (27,95%) e `insertionSort` (21,04%) consumiram **99,71%** de todo o tempo de execução do programa.
* **Eficiência dos algoritmos $O(n \log n)$:** Mesmo compilados sem otimização (`-O0`), `mergeSort` (29.999 chamadas a `intercala`), `quickSort` (19.990 chamadas a `particiona`) e `heapSort` (44.999 chamadas a `heapify`) representaram juntos menos de **0,3%** do tempo total, levando poucos milissegundos enquanto os algoritmos $O(n^2)$ levaram segundos inteiros para a mesma entrada de $n = 30.000$.
