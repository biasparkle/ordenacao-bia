# Análise Experimental dos Algoritmos de Ordenação

## 1. Metodologia

Os experimentos foram executados por meio do programa `src/bench.c` (`make bench`), compilado com `gcc -std=c11 -O2 -Wall -Wextra -Werror`. Foram avaliados os **6 algoritmos** em **4 tamanhos de entrada** ($n \in \{1.000, 5.000, 20.000, 50.000\}$), sob **3 distribuições** (`aleatorio`, `ordenado` e `invertido`), com **5 repetições** por combinação (totalizando 360 execuções registradas em `docs/resultados.csv`).

O tempo de execução foi aferido em milissegundos usando `clock_gettime(CLOCK_MONOTONIC, ...)`, e cada tabela abaixo apresenta a **média aritmética das 5 repetições** para tempo, comparações e trocas/movimentações.

---

## 2. Resultados Experimentais (Médias das 5 Repetições)

### 2.1. Entrada Aleatória (`aleatorio`)

| Algoritmo | $n = 1.000$ | $n = 5.000$ | $n = 20.000$ | $n = 50.000$ |
| :--- | :---: | :---: | :---: | :---: |
| **Bubble** | 3,208 ms (498.775c / 247.700t) | 67,670 ms (12,49Mc / 6,26Mt) | 1041,859 ms (199,97Mc / 100,22Mt) | 6376,473 ms (1.249,95Mc / 624,56Mt) |
| **Selection** | 1,829 ms (499.500c / 993t) | 40,395 ms (12,50Mc / 4.990t) | 577,378 ms (199,99Mc / 19.988t) | 3625,788 ms (1.249,98Mc / 49.990t) |
| **Insertion** | 0,299 ms (248.693c / 247.700t) | 5,503 ms (6,26Mc / 6,26Mt) | 82,365 ms (100,24Mc / 100,22Mt) | 522,205 ms (624,61Mc / 624,56Mt) |
| **Merge** | 0,344 ms (8.701c / 9.976t) | 0,378 ms (55.208c / 61.808t) | 1,622 ms (260.805c / 287.232t) | 4,627 ms (718.170c / 784.464t) |
| **Quick** | 0,052 ms (10.919c / 6.931t) | 0,267 ms (69.721c / 41.916t) | 1,177 ms (333.493c / 195.436t) | 3,461 ms (943.288c / 541.712t) |
| **Heap** | 0,088 ms (16.844c / 9.075t) | 0,409 ms (107.652c / 57.098t) | 1,894 ms (510.728c / 268.392t) | 5,636 ms (1.409.735c / 737.458t) |

### 2.2. Entrada Já Ordenada (`ordenado`)

| Algoritmo | $n = 1.000$ | $n = 5.000$ | $n = 20.000$ | $n = 50.000$ |
| :--- | :---: | :---: | :---: | :---: |
| **Bubble** | 0,002 ms (999c / 0t) | 0,007 ms (4.999c / 0t) | 0,024 ms (19.999c / 0t) | 0,070 ms (49.999c / 0t) |
| **Selection** | 1,666 ms (499.500c / 0t) | 35,851 ms (12,50Mc / 0t) | 579,171 ms (199,99Mc / 0t) | 3655,938 ms (1.249,98Mc / 0t) |
| **Insertion** | 0,002 ms (999c / 0t) | 0,008 ms (4.999c / 0t) | 0,027 ms (19.999c / 0t) | 0,078 ms (49.999c / 0t) |
| **Merge** | 0,030 ms (5.044c / 9.976t) | 0,134 ms (32.004c / 61.808t) | 0,469 ms (148.016c / 287.232t) | 1,562 ms (401.952c / 784.464t) |
| **Quick** | 0,017 ms (7.987c / 4.960t) | 0,062 ms (51.822c / 30.713t) | 0,243 ms (247.248c / 142.837t) | 0,704 ms (684.481c / 398.052t) |
| **Heap** | 0,108 ms (17.583c / 9.708t) | 0,310 ms (112.126c / 60.932t) | 1,307 ms (529.074c / 282.878t) | 3,137 ms (1.455.438c / 773.304t) |

### 2.3. Entrada Invertida (`invertido`)

| Algoritmo | $n = 1.000$ | $n = 5.000$ | $n = 20.000$ | $n = 50.000$ |
| :--- | :---: | :---: | :---: | :---: |
| **Bubble** | 5,530 ms (499.500c / 499.500t) | 118,385 ms (12,50Mc / 12,50Mt) | 1933,527 ms (199,99Mc / 199,99Mt) | 11890,970 ms (1.249,98Mc / 1.249,98Mt) |
| **Selection** | 2,179 ms (499.500c / 500t) | 37,255 ms (12,50Mc / 2.500t) | 574,341 ms (199,99Mc / 10.000t) | 3644,301 ms (1.249,98Mc / 25.000t) |
| **Insertion** | 0,995 ms (499.500c / 499.500t) | 14,335 ms (12,50Mc / 12,50Mt) | 168,624 ms (199,99Mc / 199,99Mt) | 1040,725 ms (1.249,98Mc / 1.249,98Mt) |
| **Merge** | 0,024 ms (4.932c / 9.976t) | 0,118 ms (29.804c / 61.808t) | 0,454 ms (139.216c / 287.232t) | 1,540 ms (382.512c / 784.464t) |
| **Quick** | 0,019 ms (8.406c / 5.506t) | 0,542 ms (53.682c / 33.720t) | 0,313 ms (255.199c / 155.157t) | 0,952 ms (706.118c / 424.520t) |
| **Heap** | 0,054 ms (15.965c / 8.316t) | 0,310 ms (103.227c / 53.436t) | 1,238 ms (493.307c / 254.334t) | 3,609 ms (1.366.047c / 698.892t) |

*(Legenda: `c` = comparações; `t` = trocas/movimentações; `M` = milhões).*

---

## 3. Discussão: Teoria vs. Prática

### 3.1. Escala Quadrática $O(n^2)$ versus Linearítmica $O(n \log n)$
Quando $n$ aumenta **50 vezes** (de $1.000$ para $50.000$), a teoria prevê que algoritmos $O(n^2)$ aumentem seu trabalho em aproximadamente $50^2 = 2.500$ vezes. Na prática, em entradas aleatórias:
* **Bubble Sort** saltou de `3,208 ms` para `6376,473 ms` (fator de **1.988x**), realizando quase $1,25 \times 10^9$ comparações, valor exato da fórmula $\frac{n(n-1)}{2} = 1.249.975.000$.
* **Quick Sort** passou de `0,052 ms` para `3,461 ms` (fator de apenas **66x**), e **Merge Sort** foi de `0,344 ms` para `4,627 ms` (**13x**). Para $n = 50.000$, o Quick Sort foi mais de **1.800 vezes mais rápido** que o Bubble Sort.

### 3.2. Comportamento no Melhor Caso (`ordenado`)
Em entradas já ordenadas, a otimização de parada antecipada do **Bubble Sort** (`bool trocou`) e o laço interno do **Insertion Sort** transformam ambos em algoritmos **$O(n)$**:
* Ambos executaram exatamente $n - 1 = 49.999$ comparações e $0$ trocas para $n = 50.000$, terminando em **0,070 ms** e **0,078 ms** — superando inclusive os algoritmos $O(n \log n)$, que ainda precisam dividir o vetor ou construir a heap.
* Por outro lado, o **Selection Sort** não possui parada antecipada: mesmo sem fazer nenhuma troca (`0t`), ele realizou exatamente $1.249.975.000$ comparações e levou **3655,938 ms**, confirmando sua complexidade $\Theta(n^2)$ em todos os casos.

### 3.3. Comportamento no Pior Caso (`invertido`) e Escolha do Pivô no Quick Sort
* **Degradação dos básicos:** Em ordem decrescente, **Bubble** e **Insertion** atingem seu pior caso quadrático com $1.249.975.000$ comparações e $1.249.975.000$ trocas/deslocamentos. Ainda assim, o **Insertion Sort** (`1040,725 ms`) foi mais de **11 vezes mais rápido** que o **Bubble Sort** (`11890,970 ms`), pois deslocamentos sequenciais em memória aproveitam melhor o *cache* do processador do que trocas completas de três atribuições.
* **Eficácia do pivô do meio:** Caso o Quick Sort escolhesse o primeiro ou último elemento como pivô, entradas `ordenado` e `invertido` causariam partições desbalanceadas e tempo $O(n^2)$. Com a escolha do **pivô central** (`ini + (fim - ini) / 2`), o Quick Sort manteve comportamento $O(n \log n)$ e obteve seus menores tempos justamente nesses cenários (`0,704 ms` em ordenado e `0,952 ms` em invertido para $n = 50.000$).

### 3.4. Trade-offs entre Merge, Quick e Heap Sort
* **Quick Sort** foi o mais rápido na média (`3,461 ms` em aleatório $n = 50.000$) por ser *in-place* (sem alocação dinâmica) e ter excelente localidade de cache.
* **Merge Sort** apresentou o comportamento mais previsível e o menor número de comparações em entradas aleatórias (`718.170`), porém exige $O(n)$ de memória auxiliar extra e realiza cópias constantes de volta ao vetor original (`784.464` movimentações).
* **Heap Sort** garantiu tempo $O(n \log n)$ no pior caso sem memória extra ($O(1)$), mas foi ligeiramente mais lento que Quick e Merge (`5,636 ms` em aleatório $n = 50.000$) devido aos saltos não sequenciais na memória (`2*i + 1` e `2*i + 2`) e ao maior número de comparações (`1.409.735`).
