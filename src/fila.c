#include <stdlib.h>
#include "fila.h"

Fila criar_fila(void) {
    Fila f;
    f.inicio = NULL;
    f.fim = NULL;
    f.tamanho = 0;
    return f;
}

int ehvazia(Fila *f) {
    if (f == NULL || f->inicio == NULL) return 1;
    return 0;
}

int tamanho_fila(Fila *f) {
    if (f == NULL) return 0;
    return f->tamanho;
}

// Insere no final da fila em O(1) mantendo a ligacao circular (fim->prox = inicio)
int enfileirar(Fila *f, int indice) {
    if (f == NULL) return 0;

    NoFila *novo = malloc(sizeof(NoFila));
    if (novo == NULL) return 0;

    novo->indice = indice;

    if (f->inicio == NULL) {
        // Fila vazia: o novo no e inicio e fim ao mesmo tempo
        f->inicio = novo;
    } else {
        f->fim->prox = novo;
    }

    novo->prox = f->inicio; // Mantem a fila circular ligando o ultimo no ao primeiro
    f->fim = novo;
    f->tamanho++;
    return 1;
}

// Remove o primeiro elemento da fila em O(1) e devolve o indice pelo ponteiro 'saida'
int desenfileirar(Fila *f, int *saida) {
    if (ehvazia(f) || saida == NULL) return 0;

    NoFila *temp = f->inicio;
    *saida = temp->indice;

    if (f->tamanho == 1) {
        // Era o unico elemento: a fila fica vazia
        f->inicio = NULL;
        f->fim = NULL;
    } else {
        f->inicio = temp->prox;
        f->fim->prox = f->inicio; // Atualiza o ponteiro do fim para manter a circularidade
    }

    free(temp);
    f->tamanho--;
    return 1;
}

// Remove todos os nos restantes para evitar vazamento de memoria
void limpar_fila(Fila *f) {
    int lixo;
    while (!ehvazia(f)) {
        desenfileirar(f, &lixo);
    }
}
