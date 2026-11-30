#include <stdio.h>
#include <stdlib.h>
#include "../algoritmos.h"

static void intercala(int v[], int aux[], int ini, int meio, int fim, Metricas *m) {
    int i = ini;
    int j = meio + 1;
    int k = ini;

    while (i <= meio && j <= fim) {
        m->comparacoes++;
        if (v[i] <= v[j]) {
            aux[k++] = v[i++];
        } else {
            aux[k++] = v[j++];
        }
    }

    while (i <= meio) {
        aux[k++] = v[i++];
    }

    while (j <= fim) {
        aux[k++] = v[j++];
    }

    for (int idx = ini; idx <= fim; idx++) {
        v[idx] = aux[idx];
        m->trocas++;
    }
}

static void mergeRec(int v[], int aux[], int ini, int fim, Metricas *m) {
    if (ini >= fim) {
        return;
    }

    int meio = ini + (fim - ini) / 2;
    mergeRec(v, aux, ini, meio, m);
    mergeRec(v, aux, meio + 1, fim, m);
    intercala(v, aux, ini, meio, fim, m);
}

void mergeSort(int v[], int n, Metricas *m) {
    if (n < 2) {
        return;
    }

    int *aux = malloc((size_t)n * sizeof(int));
    if (aux == NULL) {
        fprintf(stderr, "Erro: falha ao alocar vetor auxiliar no mergeSort.\n");
        return;
    }

    mergeRec(v, aux, 0, n - 1, m);
    free(aux);
}
