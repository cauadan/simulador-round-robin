#include <stddef.h>
#include "processo.h"

// Cria e inicializa um processo com tempoRestante igual a duracao
Processo criar_processo(int id, int tempoChegada, int duracao, int prioridade) {
    Processo p;
    p.id = id;
    p.tempoChegada = tempoChegada;
    p.duracao = duracao;
    p.prioridade = prioridade;
    p.tempoRestante = duracao;

    p.tempoInicio = -1; // Ainda nao recebeu a CPU
    p.tempoTermino = 0;
    p.tempoRetorno = 0;
    p.tempoEspera = 0;
    p.tempoResposta = 0;

    return p;
}

// Compara dois processos: primeiro por tempoChegada; em caso de empate, menor id vem antes
static int vem_antes_chegada(Processo a, Processo b) {
    if (a.tempoChegada != b.tempoChegada) {
        return a.tempoChegada < b.tempoChegada;
    }
    return a.id < b.id;
}

// Insertion Sort para ordenar os processos por ordem de chegada antes da simulacao
void ordenar_por_chegada(Processo *v, int tam) {
    if (v == NULL || tam <= 1) return;

    int i, j;
    Processo chave;

    for (i = 1; i < tam; i++) {
        chave = v[i];
        j = i - 1;
        while (j >= 0 && vem_antes_chegada(chave, v[j])) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}

// Insertion Sort para reordenar por id (P1, P2, ...) na hora de exibir a tabela final
void ordenar_por_id(Processo *v, int tam) {
    if (v == NULL || tam <= 1) return;

    int i, j;
    Processo chave;

    for (i = 1; i < tam; i++) {
        chave = v[i];
        j = i - 1;
        while (j >= 0 && v[j].id > chave.id) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}
