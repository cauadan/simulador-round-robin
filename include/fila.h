#ifndef FILA_H
#define FILA_H

// Fila circular dinamica usada como fila de prontos no Round Robin.
typedef struct {
    int *itens;
    int inicio;
    int fim;
    int tamanho;
    int capacidade;
} FilaCircular;

int fila_criar(FilaCircular *f, int capacidade);
void fila_liberar(FilaCircular *f);
int fila_vazia(const FilaCircular *f);
int fila_cheia(const FilaCircular *f);
int fila_enfileirar(FilaCircular *f, int valor);
int fila_desenfileirar(FilaCircular *f, int *valor);

#endif
