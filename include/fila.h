#ifndef FILA_H
#define FILA_H

// No da fila circular encadeada (guarda o indice do processo no vetor)
typedef struct NoFila {
    int indice;
    struct NoFila *prox;
} NoFila;

// Fila circular usada como fila de prontos no Round Robin (fim->prox aponta para inicio)
typedef struct Fila {
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} Fila;

Fila criar_fila(void);

int ehvazia(Fila *f);

int tamanho_fila(Fila *f);

int enfileirar(Fila *f, int indice);

int desenfileirar(Fila *f, int *saida);

void limpar_fila(Fila *f);

#endif
