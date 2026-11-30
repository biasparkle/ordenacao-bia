#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "algoritmos.h"

typedef void (*FuncaoSort)(int[], int, Metricas *);

static void executaAlgoritmo(const char *nome, FuncaoSort fn, const int *orig, int n) {
    int *copia = malloc((size_t)n * sizeof(int));
    if (copia == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria para copia.\n");
        return;
    }
    memcpy(copia, orig, (size_t)n * sizeof(int));

    Metricas m = {0, 0};
    clock_t inicio = clock();
    fn(copia, n, &m);
    clock_t fim = clock();

    double tempo_ms = (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
    printf("%-10s | tempo: %8.3f ms | comparacoes: %12lu | trocas: %12lu\n",
           nome, tempo_ms, m.comparacoes, m.trocas);

    free(copia);
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Uso: %s <n> [algoritmo]\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Erro: <n> deve ser um inteiro positivo.\n");
        return 1;
    }

    const char *nomes[] = {"bubble", "selection", "insertion", "merge", "quick", "heap"};
    FuncaoSort funcoes[] = {bubbleSort, selectionSort, insertionSort, mergeSort, quickSort, heapSort};
    int total_algs = 6;

    int *orig = malloc((size_t)n * sizeof(int));
    if (orig == NULL) {
        fprintf(stderr, "Erro: falha ao alocar vetor original.\n");
        return 1;
    }

    srand(42);
    for (int i = 0; i < n; i++) {
        orig[i] = rand() % 1000000;
    }

    if (argc == 3) {
        int encontrou = 0;
        for (int i = 0; i < total_algs; i++) {
            if (strcmp(argv[2], nomes[i]) == 0) {
                executaAlgoritmo(nomes[i], funcoes[i], orig, n);
                encontrou = 1;
                break;
            }
        }
        if (!encontrou) {
            fprintf(stderr, "Erro: algoritmo '%s' desconhecido.\n", argv[2]);
            free(orig);
            return 1;
        }
    } else {
        for (int i = 0; i < total_algs; i++) {
            executaAlgoritmo(nomes[i], funcoes[i], orig, n);
        }
    }

    free(orig);
    return 0;
}
