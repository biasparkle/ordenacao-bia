#include <stdbool.h>
#include "../algoritmos.h"

static void troca(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(int v[], int n, Metricas *m) {
    if (n < 2) {
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        bool trocou = false;

        for (int j = 0; j < n - 1 - i; j++) {
            m->comparacoes++;
            if (v[j] > v[j + 1]) {
                troca(&v[j], &v[j + 1]);
                m->trocas++;
                trocou = true;
            }
        }

        if (!trocou) {
            break;
        }
    }
}