# Análise Experimental dos Algoritmos de Ordenação

## 1. Metodologia e Critérios de Contagem

Os experimentos foram executados pelo programa `src/bench.c` (`make bench`), compilado com `gcc -std=c11 -O2 -Wall -Wextra -Werror`. Foram avaliados os **6 algoritmos** nos tamanhos $n \in \{1.000, 5.000, 10.000, 50.000\}$, além de $n = 500.000$ para os três algoritmos avançados (`merge`, `quick` e `heap`), sob **3 tipos de entrada** (`aleatoria`, `crescente` e `decrescente`).

Para cada combinação, foram executadas **5 repetições** inicializadas com `srand(42)`, medindo exclusivamente o tempo da função de ordenação via `clock()` e registrando a **média aritmética** em `docs/resultados.csv` (81 combinações + cabeçalho = 82 linhas).

### Critérios de Contagem das Métricas

| Algoritmo | Comparações (`comparacoes`) | Trocas / Movimentações (`trocas`) |
| :--- | :--- | :--- |
| **Bubble Sort** | Cada comparação entre vizinhos `v[j] > v[j + 1]`. | Cada troca completa de dois elementos adjacentes (`troca`). |
| **Selection Sort** | Cada comparação `v[j] < v[menor]` na busca pelo mínimo. | Cada troca `troca(&v[i], &v[menor])` apenas quando `menor != i`. |
| **Insertion Sort** | Cada avaliação `v[j] > chave` dentro do `while` (incluindo a falsa que encerra o laço). | Cada deslocamento de elemento para a direita (`v[j + 1] = v[j]`). |
| **Merge Sort** | Cada comparação `v[i] <= v[j]` durante a intercalação. | Cada cópia de retorno do vetor auxiliar para o vetor principal (`v[idx] = aux[idx]`). |
| **Quick Sort** | Cada comparação `v[j] <= pivo` na partição de Lomuto. | Cada troca na partição (posicionamento do pivô central no fim, trocas no laço e posição final do pivô). |
| **Heap Sort** | Cada comparação de filho esquerdo/direito com o maior elemento no `heapify`. | Cada troca entre pai e maior filho no `heapify` e entre raiz e fim do heap. |

---

## 2. Resultados Experimentais (Médias das 5 Repetições)

### 2.1. Entrada Aleatória (`aleatoria`)

| Algoritmo | $n = 1.000$ | $n = 5.000$ | $n = 10.000$ | $n = 50.000$ | $n = 500.000$ |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Bubble** | 2,253 ms (498.720c / 249.061t) | 53,695 ms (12,49Mc / 6,32Mt) | 212,899 ms (49,99Mc / 24,97Mt) | 7130,392 ms (1.249,97Mc / 623,38Mt) | — |
| **Selection** | 1,249 ms (499.500c / 991t) | 31,085 ms (12,50Mc / 4.989t) | 125,677 ms (50,00Mc / 9.992t) | 3149,700 ms (1.249,98Mc / 49.990t) | — |
| **Insertion** | 0,292 ms (250.055c / 249.061t) | 5,420 ms (6,32Mc / 6,32Mt) | 18,075 ms (24,98Mc / 24,97Mt) | 433,658 ms (623,43Mc / 623,38Mt) | — |
| **Merge** | 0,056 ms (8.710c / 9.976t) | 0,306 ms (55.251c / 61.808t) | 0,670 ms (120.520c / 133.616t) | 3,785 ms (718.360c / 784.464t) | 47,347 ms (8,84Mc / 9,48Mt) |
| **Quick** | 0,044 ms (10.190c / 6.292t) | 0,239 ms (66.428c / 40.928t) | 0,526 ms (146.140c / 86.861t) | 3,147 ms (907.152c / 515.695t) | 37,090 ms (11,81Mc / 6,71Mt) |
| **Heap** | 0,062 ms (16.856c / 9.069t) | 0,355 ms (107.607c / 57.016t) | 0,832 ms (235.203c / 124.088t) | 4,368 ms (1,41Mc / 737.386t) | 62,302 ms (17,40Mc / 9,02Mt) |

### 2.2. Entrada Crescente (`crescente`)

| Algoritmo | $n = 1.000$ | $n = 5.000$ | $n = 10.000$ | $n = 50.000$ | $n = 500.000$ |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Bubble** | 0,002 ms (999c / 0t) | 0,006 ms (4.999c / 0t) | 0,010 ms (9.999c / 0t) | 0,047 ms (49.999c / 0t) | — |
| **Selection** | 1,249 ms (499.500c / 0t) | 31,126 ms (12,50Mc / 0t) | 125,809 ms (50,00Mc / 0t) | 3146,274 ms (1.249,98Mc / 0t) | — |
| **Insertion** | 0,002 ms (999c / 0t) | 0,011 ms (4.999c / 0t) | 0,013 ms (9.999c / 0t) | 0,061 ms (49.999c / 0t) | — |
| **Merge** | 0,015 ms (5.044c / 9.976t) | 0,078 ms (32.004c / 61.808t) | 0,350 ms (69.008c / 133.616t) | 1,007 ms (401.952c / 784.464t) | 11,152 ms (4,78Mc / 9,48Mt) |
| **Quick** | 0,010 ms (7.987c / 4.960t) | 0,058 ms (51.822c / 30.713t) | 0,160 ms (113.631c / 66.421t) | 0,756 ms (684.481c / 398.052t) | 8,758 ms (8,48Mc / 4,72Mt) |
| **Heap** | 0,043 ms (17.583c / 9.708t) | 0,273 ms (112.126c / 60.932t) | 0,527 ms (244.460c / 131.956t) | 2,689 ms (1,46Mc / 773.304t) | 31,253 ms (17,84Mc / 9,36Mt) |

### 2.3. Entrada Decrescente (`decrescente`)

| Algoritmo | $n = 1.000$ | $n = 5.000$ | $n = 10.000$ | $n = 50.000$ | $n = 500.000$ |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Bubble** | 3,921 ms (499.500c / 499.500t) | 98,449 ms (12,50Mc / 12,50Mt) | 398,053 ms (50,00Mc / 50,00Mt) | 9899,580 ms (1.249,98Mc / 1.249,98Mt) | — |
| **Selection** | 1,220 ms (499.500c / 500t) | 31,160 ms (12,50Mc / 2.500t) | 125,234 ms (50,00Mc / 5.000t) | 3145,140 ms (1.249,98Mc / 25.000t) | — |
| **Insertion** | 0,363 ms (499.500c / 499.500t) | 14,159 ms (12,50Mc / 12,50Mt) | 32,034 ms (50,00Mc / 50,00Mt) | 868,872 ms (1.249,98Mc / 1.249,98Mt) | — |
| **Merge** | 0,014 ms (4.932c / 9.976t) | 0,079 ms (29.804c / 61.808t) | 0,202 ms (64.608c / 133.616t) | 0,909 ms (382.512c / 784.464t) | 10,276 ms (4,69Mc / 9,48Mt) |
| **Quick** | 0,013 ms (8.406c / 5.506t) | 0,068 ms (53.682c / 33.720t) | 0,166 ms (117.534c / 72.675t) | 0,838 ms (706.118c / 424.520t) | 9,801 ms (8,70Mc / 5,02Mt) |
| **Heap** | 0,039 ms (15.965c / 8.316t) | 0,302 ms (103.227c / 53.436t) | 0,552 ms (226.682c / 116.696t) | 2,873 ms (1,37Mc / 698.892t) | 32,244 ms (16,98Mc / 8,67Mt) |

*(Legenda: `c` = comparações; `t` = trocas/movimentações; `M` = milhões).*

---

## 3. Teste de Dobrar $n$ ($5.000 \to 10.000$)

Quando dobramos o tamanho da entrada aleatória de $n = 5.000$ para $n = 10.000$ (fator $2\times$):

| Algoritmo | Complexidade Teórica | Razão Esperada ao Dobrar $n$ | Tempo ($5.000 \to 10.000$) | Razão Observada no Tempo | Razão nas Comparações |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Bubble** | $O(n^2)$ | $\approx 4,0\times$ | $53,695 \to 212,899$ ms | **3,96x** | **4,00x** |
| **Selection** | $O(n^2)$ | $\approx 4,0\times$ | $31,085 \to 125,677$ ms | **4,04x** | **4,00x** |
| **Insertion** | $O(n^2)$ | $\approx 4,0\times$ | $5,420 \to 18,075$ ms | **3,33x** | **3,95x** |
| **Merge** | $O(n \log n)$ | $\approx 2,16\times$ | $0,306 \to 0,670$ ms | **2,19x** | **2,18x** |
| **Quick** | $O(n \log n)$ | $\approx 2,16\times$ | $0,239 \to 0,526$ ms | **2,20x** | **2,20x** |
| **Heap** | $O(n \log n)$ | $\approx 2,16\times$ | $0,355 \to 0,832$ ms | **2,34x** | **2,19x** |

Os fatores observados acompanham fielmente a teoria: os algoritmos quadráticos quadruplicam o trabalho ($\approx 4\times$), enquanto os algoritmos $O(n \log n)$ crescem pouco acima do dobro ($\approx 2,16\times$, correspondente a $2 \cdot \frac{\log_2 10000}{\log_2 5000}$).

---

## 4. Discussão: Teoria vs. Prática

### 4.1. Entrada Aleatória e Escala até $n = 500.000$
* No **Bubble Sort**, as comparações em entrada aleatória ficaram ligeiramente abaixo do limite máximo teórico $\frac{n(n-1)}{2} = 1.249.975.000$ (registrando `1.249.971.919` em $n = 50.000$) porque a parada antecipada interrompe o laço nas últimas passadas quando o subvetor restante já se encontra ordenado.
* Entre os algoritmos $O(n \log n)$, o **Quick Sort** foi o mais rápido em todos os tamanhos (`3,147 ms` em $50.000$ e `37,090 ms` em $500.000$), seguido pelo **Merge Sort** (`47,347 ms` em $500.000$) e pelo **Heap Sort** (`62,302 ms` em $500.000$). Para $n = 50.000$, o Quick Sort foi mais de **2.200 vezes mais rápido** que o Bubble Sort.

### 4.2. Melhor Caso (`crescente`)
* Em entradas crescentes, **Bubble Sort** (com `bool trocou`) e **Insertion Sort** executam exatamente $n - 1 = 49.999$ comparações e $0$ trocas ($O(n)$), concluindo $n = 50.000$ em **0,047 ms** e **0,061 ms** — mais rápidos que Quick (`0,756 ms`), Merge (`1,007 ms`) e Heap (`2,689 ms`).
* O **Selection Sort** não possui parada antecipada: realiza exatamente $\frac{n(n-1)}{2} = 1.249.975.000$ comparações mesmo quando não faz nenhuma troca (`0t`), levando **3146,274 ms**.

### 4.3. Pior Caso (`decrescente`) e Eficácia do Pivô Central
* Em ordem decrescente, **Bubble**, **Selection** e **Insertion** realizam exatamente $\frac{n(n-1)}{2} = 1.249.975.000$ comparações para $n = 50.000$.
* Mesmo executando o mesmo número de operações elementares que o Bubble Sort (`1.249.975.000` deslocamentos contra `1.249.975.000` trocas), o **Insertion Sort** (`868,872 ms`) foi mais de **11 vezes mais rápido** que o **Bubble Sort** (`9899,580 ms`) porque cada deslocamento no Insertion consiste em **apenas 1 atribuição** (`v[j + 1] = v[j]`), enquanto cada troca no Bubble exige **3 atribuições** via variável temporária.
* No **Quick Sort**, a escolha do **pivô do meio** (`ini + (fim - ini) / 2`) evitou a degeneração $O(n^2)$ em entradas ordenadas e decrescentes, mantendo o tempo em **0,756 ms** e **0,838 ms** para $n = 50.000$ (e **8,758 ms** / **9,801 ms** para $n = 500.000$).

---

## 5. Conclusão: Qual Algoritmo Usar em Cada Situação?

* **Uso geral em memória principal (máxima velocidade média):** **Quick Sort** (com pivô central ou mediana de três), pois é *in-place* ($O(1)$ de memória extra) e obteve os menores tempos médios em todas as escalas.
* **Quando estabilidade é obrigatória ou o pior caso precisa ser garantido:** **Merge Sort**, pois preserva a ordem relativa de chaves iguais e garante $O(n \log n)$ em qualquer distribuição, ao custo de $O(n)$ de memória auxiliar.
* **Sistemas embarcados ou restrição rígida de memória com garantia $O(n \log n)$:** **Heap Sort**, que combina complexidade garantida $O(n \log n)$ no pior caso com memória auxiliar constante $O(1)$.
* **Vetores pequenos ($n \le 50$) ou dados quase ordenados:** **Insertion Sort**, por ter sobrecarga mínima, ser estável e atingir complexidade linear $O(n)$ quando a entrada já está ordenada ou quase ordenada.
* **Bubble Sort e Selection Sort:** Recomendados apenas para fins didáticos (ou, no caso do Selection, cenários muito específicos em que o custo de escrita/troca na memória seja extremamente alto e o número de comparações não seja gargalo).
