#include "../algoritmos.h"

static void troca(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void selectionSort(int v[], int n, Metricas *m) {
    if (n < 2) {
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        int menor = i;

        for (int j = i + 1; j < n; j++) {
            m->comparacoes++;
            if (v[j] < v[menor]) {
                menor = j;
            }
        }

        if (menor != i) {
            troca(&v[i], &v[menor]);
            m->trocas++;
        }
    }
}
