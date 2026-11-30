#include "../algoritmos.h"

static void troca(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void heapify(int v[], int n, int i, Metricas *m) {
    int maior = i;
    int esq = 2 * i + 1;
    int dir = 2 * i + 2;

    if (esq < n) {
        m->comparacoes++;
        if (v[esq] > v[maior]) {
            maior = esq;
        }
    }

    if (dir < n) {
        m->comparacoes++;
        if (v[dir] > v[maior]) {
            maior = dir;
        }
    }

    if (maior != i) {
        troca(&v[i], &v[maior]);
        m->trocas++;
        heapify(v, n, maior, m);
    }
}

void heapSort(int v[], int n, Metricas *m) {
    if (n < 2) {
        return;
    }

    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(v, n, i, m);
    }

    for (int fim = n - 1; fim >= 1; fim--) {
        troca(&v[0], &v[fim]);
        m->trocas++;
        heapify(v, fim, 0, m);
    }
}
