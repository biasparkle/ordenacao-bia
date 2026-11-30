#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/algoritmos.h"

typedef void (*FuncaoSort)(int[], int, Metricas *);

static long somaVetor(const int v[], int n) {
    if (v == NULL || n <= 0) {
        return 0;
        }

    long soma = 0;
    for (int i = 0; i < n; i++) {
        soma += v[i];
    }
    return soma;
}

static int verifica(const int v[], int n, long somaOriginal) {
    if (v == NULL || n <= 0) {
        return somaOriginal == 0;
        }
    
    for (int i = 0; i < n - 1; i++) {
        if (v[i] > v[i + 1]) {
            return 0;
        }
    }
    if (somaVetor(v, n) != somaOriginal) {
        return 0;
    }
    return 1;
}

static int rodaCaso(const char *nomeAlg, const char *nomeCaso, FuncaoSort fn, const int orig[], int n) {
    int *v = NULL;
    if (n > 0) {
        v = malloc((size_t)n * sizeof(int));
        if (v == NULL) {
            printf("FALHOU: %s - %s (erro de memoria)\n", nomeAlg, nomeCaso);
            return 1;
        }
        memcpy(v, orig, (size_t)n * sizeof(int));
    }

    long somaAntes = somaVetor(v, n);
    Metricas m = {0, 0};
    fn(v, n, &m);

    int ok = verifica(v, n, somaAntes);
    free(v);

    if (ok) {
        printf("PASSOU: %s - %s\n", nomeAlg, nomeCaso);
        return 0;
    } else {
        printf("FALHOU: %s - %s\n", nomeAlg, nomeCaso);
        return 1;
    }
}

static int testaAlgoritmo(const char *nome, FuncaoSort fn) {
    int falhas = 0;

    int c1[] = {5, 1, 4, 2, 8, 7, 3};
    falhas += rodaCaso(nome, "aleatorio", fn, c1, 7);

    int c2[] = {1, 2, 3, 4, 5};
    falhas += rodaCaso(nome, "ja ordenado", fn, c2, 5);

    int c3[] = {9, 7, 5, 3, 1};
    falhas += rodaCaso(nome, "invertido", fn, c3, 5);

    int c4[] = {3, 1, 3, 2, 1};
    falhas += rodaCaso(nome, "com repetidos", fn, c4, 5);

    int c5[] = {-2, 5, -9, 0, 3};
    falhas += rodaCaso(nome, "com negativos", fn, c5, 5);

    int c6[] = {42};
    falhas += rodaCaso(nome, "um elemento", fn, c6, 1);

    falhas += rodaCaso(nome, "vazio (n=0)", fn, NULL, 0);

    return falhas;
}

static int testaMetricas(void) {
    int falhas = 0;
    Metricas m;

    int v1[] = {5, 1, 4, 2, 8};
    m.comparacoes = 0;
    m.trocas = 0;
    bubbleSort(v1, 5, &m);
    if (m.comparacoes == 9 && m.trocas == 4) {
        printf("PASSOU: metricas bubble {5,1,4,2,8}\n");
    } else {
        printf("FALHOU: metricas bubble {5,1,4,2,8} (esperado 9/4, obteve %lu/%lu)\n",
               m.comparacoes, m.trocas);
        falhas++;
    }

    int v2[] = {1, 2, 3, 4, 5};
    m.comparacoes = 0;
    m.trocas = 0;
    bubbleSort(v2, 5, &m);
    if (m.comparacoes == 4 && m.trocas == 0) {
        printf("PASSOU: metricas bubble {1,2,3,4,5}\n");
    } else {
        printf("FALHOU: metricas bubble {1,2,3,4,5} (esperado 4/0, obteve %lu/%lu)\n",
               m.comparacoes, m.trocas);
        falhas++;
    }

    int v3[] = {5, 1, 4, 2, 8};
m.comparacoes = 0;
m.trocas = 0;
selectionSort(v3, 5, &m);
if (m.comparacoes == 10 && m.trocas == 2) {
    printf("PASSOU: metricas selection {5,1,4,2,8}\n");
} else {
    printf("FALHOU: metricas selection {5,1,4,2,8} (esperado 10/2, obteve %lu/%lu)\n",
           m.comparacoes, m.trocas);
    falhas++;
}

    int v4[] = {5, 1, 4, 2, 8};
m.comparacoes = 0;
m.trocas = 0;
insertionSort(v4, 5, &m);
if (m.comparacoes == 7 && m.trocas == 4) {
    printf("PASSOU: metricas insertion {5,1,4,2,8}\n");
} else {
    printf("FALHOU: metricas insertion {5,1,4,2,8} (esperado 7/4, obteve %lu/%lu)\n",
           m.comparacoes, m.trocas);
    falhas++;
}

int v5[] = {5, 1, 4, 2, 8};
m.comparacoes = 0;
m.trocas = 0;
mergeSort(v5, 5, &m);
if (m.comparacoes == 8 && m.trocas == 12) {
    printf("PASSOU: metricas merge {5,1,4,2,8}\n");
} else {
    printf("FALHOU: metricas merge {5,1,4,2,8} (esperado 8/12, obteve %lu/%lu)\n",
           m.comparacoes, m.trocas);
    falhas++;
}

int v6[] = {1, 2, 3, 4, 5};
m.comparacoes = 0;
m.trocas = 0;
mergeSort(v6, 5, &m);
if (m.comparacoes == 7 && m.trocas == 12) {
    printf("PASSOU: metricas merge {1,2,3,4,5}\n");
} else {
    printf("FALHOU: metricas merge {1,2,3,4,5} (esperado 7/12, obteve %lu/%lu)\n",
           m.comparacoes, m.trocas);
    falhas++;
}

int v7[] = {5, 1, 4, 2, 8};
m.comparacoes = 0;
m.trocas = 0;
quickSort(v7, 5, &m);
if (m.comparacoes == 6 && m.trocas == 8) {
    printf("PASSOU: metricas quick {5,1,4,2,8}\n");
} else {
    printf("FALHOU: metricas quick {5,1,4,2,8} (esperado 6/8, obteve %lu/%lu)\n",
           m.comparacoes, m.trocas);
    falhas++;
}

int v8[] = {1, 2, 3, 4, 5};
m.comparacoes = 0;
m.trocas = 0;
quickSort(v8, 5, &m);
if (m.comparacoes == 6 && m.trocas == 8) {
    printf("PASSOU: metricas quick {1,2,3,4,5}\n");
} else {
    printf("FALHOU: metricas quick {1,2,3,4,5} (esperado 6/8, obteve %lu/%lu)\n",
           m.comparacoes, m.trocas);
    falhas++;
}

int v9[] = {5, 1, 4, 2, 8};
m.comparacoes = 0;
m.trocas = 0;
heapSort(v9, 5, &m);
if (m.comparacoes == 12 && m.trocas == 10) {
    printf("PASSOU: metricas heap {5,1,4,2,8}\n");
} else {
    printf("FALHOU: metricas heap {5,1,4,2,8} (esperado 12/10, obteve %lu/%lu)\n",
           m.comparacoes, m.trocas);
    falhas++;
}

int v10[] = {1, 2, 3, 4, 5};
m.comparacoes = 0;
m.trocas = 0;
heapSort(v10, 5, &m);
if (m.comparacoes == 12 && m.trocas == 10) {
    printf("PASSOU: metricas heap {1,2,3,4,5}\n");
} else {
    printf("FALHOU: metricas heap {1,2,3,4,5} (esperado 12/10, obteve %lu/%lu)\n",
           m.comparacoes, m.trocas);
    falhas++;
}

    return falhas;
}

int main(void) {
    int falhas = 0;

    falhas += testaAlgoritmo("bubble", bubbleSort);
    falhas += testaAlgoritmo("selection", selectionSort);
    falhas += testaAlgoritmo("insertion", insertionSort);
    falhas += testaAlgoritmo("merge", mergeSort);
    falhas += testaAlgoritmo("quick", quickSort);
    falhas += testaAlgoritmo("heap", heapSort);
    falhas += testaMetricas();

    if (falhas == 0) {
        printf("\nTodos os testes passaram!\n");
        return 0;
    } else {
        printf("\nTotal de falhas: %d\n", falhas);
        return 1;
    }
}
