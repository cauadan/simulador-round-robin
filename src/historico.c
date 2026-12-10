#include <stdlib.h>
#include "historico.h"

Historico criar_historico(void) {
    Historico h;
    h.inicio = NULL;
    h.fim = NULL;
    h.tamanho = 0;
    return h;
}

// Insere uma nova fatia de execucao no final da lista em O(1)
int adicionar_fatia(Historico *h, int idProcesso, int inicio, int fim) {
    if (h == NULL) return 0;

    NoFatia *novo = malloc(sizeof(NoFatia));
    if (novo == NULL) return 0;

    novo->idProcesso = idProcesso;
    novo->inicio = inicio;
    novo->fim = fim;
    novo->prox = NULL;

    if (h->inicio == NULL) {
        h->inicio = novo;
    } else {
        h->fim->prox = novo;
    }

    h->fim = novo;
    h->tamanho++;
    return 1;
}

// Libera todos os nos da lista encadeada de historico
void limpar_historico(Historico *h) {
    if (h == NULL) return;

    NoFatia *aux;
    while (h->inicio != NULL) {
        aux = h->inicio;
        h->inicio = h->inicio->prox;
        free(aux);
    }

    h->fim = NULL;
    h->tamanho = 0;
}
