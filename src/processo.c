#include <stddef.h>
#include "processo.h"

void processo_inicializar(Processo *p, int id, int tempoChegada, int duracao, int prioridade) {
    if (p == NULL) {
        return;
    }

    p->id = id;
    p->tempoChegada = tempoChegada;
    p->duracao = duracao;
    p->prioridade = prioridade;
    p->tempoRestante = duracao;

    p->tempoInicio = -1;
    p->tempoTermino = 0;
    p->tempoRetorno = 0;
    p->tempoEspera = 0;
    p->tempoResposta = 0;
}

static int deve_vir_antes_chegada(const Processo *a, const Processo *b) {
    if (a->tempoChegada != b->tempoChegada) {
        return a->tempoChegada < b->tempoChegada;
    }
    return a->id < b->id;
}

void processo_ordenar_por_chegada(Processo *lista, int n) {
    if (lista == NULL || n <= 1) {
        return;
    }

    // Insertion Sort: simples, estavel e adequado ao tamanho tipico de entrada
    for (int i = 1; i < n; i++) {
        Processo chave = lista[i];
        int j = i - 1;

        while (j >= 0 && deve_vir_antes_chegada(&chave, &lista[j])) {
            lista[j + 1] = lista[j];
            j--;
        }
        lista[j + 1] = chave;
    }
}

void processo_ordenar_por_id(Processo *lista, int n) {
    if (lista == NULL || n <= 1) {
        return;
    }

    for (int i = 1; i < n; i++) {
        Processo chave = lista[i];
        int j = i - 1;

        while (j >= 0 && lista[j].id > chave.id) {
            lista[j + 1] = lista[j];
            j--;
        }
        lista[j + 1] = chave;
    }
}
