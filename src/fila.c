#include <stdlib.h>
#include "fila.h"

int fila_criar(FilaCircular *f, int capacidade) {
    if (f == NULL || capacidade <= 0) {
        return 0;
    }

    f->itens = (int *)malloc((size_t)capacidade * sizeof(int));
    if (f->itens == NULL) {
        f->inicio = 0;
        f->fim = 0;
        f->tamanho = 0;
        f->capacidade = 0;
        return 0;
    }

    f->inicio = 0;
    f->fim = 0;
    f->tamanho = 0;
    f->capacidade = capacidade;
    return 1;
}

void fila_liberar(FilaCircular *f) {
    if (f == NULL) {
        return;
    }

    free(f->itens);
    f->itens = NULL;
    f->inicio = 0;
    f->fim = 0;
    f->tamanho = 0;
    f->capacidade = 0;
}

int fila_vazia(const FilaCircular *f) {
    if (f == NULL) {
        return 1;
    }
    return f->tamanho == 0;
}

int fila_cheia(const FilaCircular *f) {
    if (f == NULL) {
        return 0;
    }
    return f->tamanho == f->capacidade;
}

int fila_enfileirar(FilaCircular *f, int valor) {
    if (f == NULL || fila_cheia(f)) {
        return 0;
    }

    f->itens[f->fim] = valor;
    f->fim = (f->fim + 1) % f->capacidade;
    f->tamanho++;
    return 1;
}

int fila_desenfileirar(FilaCircular *f, int *valor) {
    if (f == NULL || valor == NULL || fila_vazia(f)) {
        return 0;
    }

    *valor = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % f->capacidade;
    f->tamanho--;
    return 1;
}
