#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "algoritmos.h"

typedef void (*FuncaoSort)(int[], int, Metricas *);

static void preencheVetor(int *v, int n, const char *tipo, unsigned int seed) {
    if (strcmp(tipo, "aleatorio") == 0) {
        srand(seed);
        for (int i = 0; i < n; i++) {
            v[i] = rand() % 1000000;
        }
    } else if (strcmp(tipo, "ordenado") == 0) {
        for (int i = 0; i < n; i++) {
            v[i] = i;
        }
    } else if (strcmp(tipo, "invertido") == 0) {
        for (int i = 0; i < n; i++) {
            v[i] = n - 1 - i;
        }
    }
}

static double tempoMs(struct timespec ini, struct timespec fim) {
    double seg = (double)(fim.tv_sec - ini.tv_sec) * 1000.0;
    double nseg = (double)(fim.tv_nsec - ini.tv_nsec) / 1000000.0;
    return seg + nseg;
}

int main(void) {
    const char *nomes[] = {"bubble", "selection", "insertion", "merge", "quick", "heap"};
    FuncaoSort funcoes[] = {bubbleSort, selectionSort, insertionSort, mergeSort, quickSort, heapSort};
    int total_algs = 6;

    int tamanhos[] = {1000, 5000, 20000, 50000};
    int total_tams = 4;

    const char *tipos[] = {"aleatorio", "ordenado", "invertido"};
    int total_tipos = 3;

    int repeticoes = 5;

    FILE *csv = fopen("docs/resultados.csv", "w");
    if (csv == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar docs/resultados.csv\n");
        return 1;
    }

    fprintf(csv, "algoritmo,n,tipo,repeticao,tempo_ms,comparacoes,trocas\n");

    for (int t = 0; t < total_tams; t++) {
        int n = tamanhos[t];
        int *orig = malloc((size_t)n * sizeof(int));
        int *copia = malloc((size_t)n * sizeof(int));

        if (orig == NULL || copia == NULL) {
            fprintf(stderr, "Erro: falha de alocacao para n=%d\n", n);
            free(orig);
            free(copia);
            fclose(csv);
            return 1;
        }

        for (int tp = 0; tp < total_tipos; tp++) {
            const char *tipo = tipos[tp];

            for (int r = 1; r <= repeticoes; r++) {
                preencheVetor(orig, n, tipo, (unsigned int)(100 + r));

                for (int a = 0; a < total_algs; a++) {
                    memcpy(copia, orig, (size_t)n * sizeof(int));
                    Metricas m = {0, 0};

                    struct timespec ini, fim;
                    clock_gettime(CLOCK_MONOTONIC, &ini);
                    funcoes[a](copia, n, &m);
                    clock_gettime(CLOCK_MONOTONIC, &fim);

                    double ms = tempoMs(ini, fim);
                    fprintf(csv, "%s,%d,%s,%d,%.6f,%lu,%lu\n",
                            nomes[a], n, tipo, r, ms, m.comparacoes, m.trocas);
                }
            }
            printf("Concluido: n=%d | tipo=%s\n", n, tipo);
        }

        free(orig);
        free(copia);
    }

    fclose(csv);
    printf("Benchmark finalizado! Resultados salvos em docs/resultados.csv\n");
    return 0;
}
