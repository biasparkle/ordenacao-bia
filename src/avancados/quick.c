#include "../algoritmos.h"

static void troca(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static int particiona(int v[], int ini, int fim, Metricas *m) {
    /* O pivo do meio evita o pior caso O(n^2) em vetores ja ordenados ou invertidos. */
    int meio = ini + (fim - ini) / 2;
    troca(&v[meio], &v[fim]);
    m->trocas++;

    int pivo = v[fim];
    int i = ini - 1;

    for (int j = ini; j <= fim - 1; j++) {
        m->comparacoes++;
        if (v[j] <= pivo) {
            i++;
            troca(&v[i], &v[j]);
            m->trocas++;
        }
    }

    troca(&v[i + 1], &v[fim]);
    m->trocas++;
    return i + 1;
}

static void quickRec(int v[], int ini, int fim, Metricas *m) {
    if (ini >= fim) {
        return;
    }

    int posPivo = particiona(v, ini, fim, m);
    quickRec(v, ini, posPivo - 1, m);
    quickRec(v, posPivo + 1, fim, m);
}

void quickSort(int v[], int n, Metricas *m) {
    if (n < 2) {
        return;
    }

    quickRec(v, 0, n - 1, m);
}
