#include <stdlib.h>
#include "historico.h"

void historico_inicializar(HistoricoExecucao *h) {
    if (h == NULL) {
        return;
    }

    h->inicio = NULL;
    h->fim = NULL;
    h->quantidade = 0;
}

int historico_adicionar(HistoricoExecucao *h, int idProcesso, int inicio, int fim) {
    if (h == NULL) {
        return 0;
    }

    NoFatia *novo = (NoFatia *)malloc(sizeof(NoFatia));
    if (novo == NULL) {
        return 0;
    }

    novo->idProcesso = idProcesso;
    novo->inicio = inicio;
    novo->fim = fim;
    novo->prox = NULL;

    if (h->fim == NULL) {
        h->inicio = novo;
        h->fim = novo;
    } else {
        h->fim->prox = novo;
        h->fim = novo;
    }

    h->quantidade++;
    return 1;
}

void historico_liberar(HistoricoExecucao *h) {
    if (h == NULL) {
        return;
    }

    NoFatia *atual = h->inicio;
    while (atual != NULL) {
        NoFatia *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    h->inicio = NULL;
    h->fim = NULL;
    h->quantidade = 0;
}
