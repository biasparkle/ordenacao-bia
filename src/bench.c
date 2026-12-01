#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "algoritmos.h"

typedef void (*FuncaoSort)(int[], int, Metricas *);

static void preencheVetor(int *v, int n, const char *entrada) {
    if (strcmp(entrada, "aleatoria") == 0) {
        for (int i = 0; i < n; i++) {
            v[i] = rand() % 1000000;
        }
    } else if (strcmp(entrada, "crescente") == 0) {
        for (int i = 0; i < n; i++) {
            v[i] = i;
        }
    } else if (strcmp(entrada, "decrescente") == 0) {
        for (int i = 0; i < n; i++) {
            v[i] = n - 1 - i;
        }
    }
}

static void rodaCombinacao(FILE *csv, const char *nome, FuncaoSort fn, int n, const char *entrada) {
    int *orig = malloc((size_t)n * sizeof(int));
    int *copia = malloc((size_t)n * sizeof(int));
    if (orig == NULL || copia == NULL) {
        fprintf(stderr, "Erro: falha de alocacao para n=%d\n", n);
        free(orig);
        free(copia);
        return;
    }

    srand(42);
    double soma_ms = 0.0;
    unsigned long comp = 0;
    unsigned long trocas = 0;
    int repeticoes = 5;

    for (int r = 0; r < repeticoes; r++) {
        preencheVetor(orig, n, entrada);
        memcpy(copia, orig, (size_t)n * sizeof(int));

        Metricas m = {0, 0};
        clock_t ini = clock();
        fn(copia, n, &m);
        clock_t fim = clock();

        soma_ms += (double)(fim - ini) * 1000.0 / CLOCKS_PER_SEC;
        if (r == 0) {
            comp = m.comparacoes;
            trocas = m.trocas;
        }
    }

    double media_ms = soma_ms / repeticoes;
    fprintf(csv, "%s,%d,%s,%.6f,%lu,%lu\n", nome, n, entrada, media_ms, comp, trocas);

    free(orig);
    free(copia);
}

int main(void) {
    const char *nomes[] = {"bubble", "selection", "insertion", "merge", "quick", "heap"};
    const FuncaoSort funcoes[] = {bubbleSort, selectionSort, insertionSort, mergeSort, quickSort, heapSort};
    const int tamanhos_todos[] = {1000, 5000, 10000, 50000};
    const char *entradas[] = {"aleatoria", "crescente", "decrescente"};

    FILE *csv = fopen("docs/resultados.csv", "w");
    if (csv == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar docs/resultados.csv\n");
        return 1;
    }

    fprintf(csv, "algoritmo,n,entrada,tempo_medio_ms,comparacoes,trocas\n");

    for (int a = 0; a < 6; a++) {
        for (int t = 0; t < 4; t++) {
            for (int e = 0; e < 3; e++) {
                rodaCombinacao(csv, nomes[a], funcoes[a], tamanhos_todos[t], entradas[e]);
            }
        }
        printf("Concluido (ate 50.000): %s\n", nomes[a]);
    }

    for (int a = 3; a < 6; a++) {
        for (int e = 0; e < 3; e++) {
            rodaCombinacao(csv, nomes[a], funcoes[a], 500000, entradas[e]);
        }
        printf("Concluido (500.000): %s\n", nomes[a]);
    }

    fclose(csv);
    printf("Benchmark finalizado! Resultados salvos em docs/resultados.csv\n");
    return 0;
}
