#include <stddef.h>
#include <stdlib.h>
#include "escalonador.h"

/* === 1. Processo e Ordenacao (Insertion Sort) === */

// Cria um processo com tempoRestante igual a duracao e tempoInicio = -1
Processo criar_processo(int id, int tempoChegada, int duracao, int prioridade) {
    Processo p = {
        .id = id, .tempoChegada = tempoChegada, .duracao = duracao,
        .prioridade = prioridade, .tempoRestante = duracao, .tempoInicio = -1
    };
    return p;
}

// Insertion Sort por tempo de chegada (em caso de empate, menor id vem primeiro)
void ordenar_por_chegada(Processo *v, int tam) {
    if (v == NULL || tam <= 1) return;
    for (int i = 1; i < tam; i++) {
        Processo chave = v[i];
        int j = i - 1;
        while (j >= 0 && (v[j].tempoChegada > chave.tempoChegada ||
               (v[j].tempoChegada == chave.tempoChegada && v[j].id > chave.id))) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}

// Insertion Sort por id (P1, P2, ...) para exibir a tabela final organizada
void ordenar_por_id(Processo *v, int tam) {
    if (v == NULL || tam <= 1) return;
    for (int i = 1; i < tam; i++) {
        Processo chave = v[i];
        int j = i - 1;
        while (j >= 0 && v[j].id > chave.id) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}

/* === 2. Fila Circular Encadeada (Fila de Prontos) === */

Fila criar_fila(void) {
    Fila f = {NULL, NULL, 0};
    return f;
}

int ehvazia(Fila *f) { return (f == NULL || f->inicio == NULL); }
int tamanho_fila(Fila *f) { return (f == NULL) ? 0 : f->tamanho; }

// Insere no final em O(1) mantendo a ligacao circular (fim->prox = inicio)
int enfileirar(Fila *f, int indice) {
    if (f == NULL) return 0;
    NoFila *novo = malloc(sizeof(NoFila));
    if (novo == NULL) return 0;

    novo->indice = indice;
    if (f->inicio == NULL) {
        f->inicio = novo;
    } else {
        f->fim->prox = novo;
    }
    novo->prox = f->inicio; // Liga o ultimo no de volta ao inicio
    f->fim = novo;
    f->tamanho++;
    return 1;
}

// Remove o primeiro da fila em O(1) e devolve o indice pelo ponteiro 'saida'
int desenfileirar(Fila *f, int *saida) {
    if (ehvazia(f) || saida == NULL) return 0;
    NoFila *temp = f->inicio;
    *saida = temp->indice;

    if (f->tamanho == 1) {
        f->inicio = NULL;
        f->fim = NULL;
    } else {
        f->inicio = temp->prox;
        f->fim->prox = f->inicio; // Mantem a fila circular apos remover o inicio
    }
    free(temp);
    f->tamanho--;
    return 1;
}

void limpar_fila(Fila *f) {
    int lixo;
    while (!ehvazia(f)) desenfileirar(f, &lixo);
}

/* === 3. Lista Encadeada de Historico (Diagrama de Gantt) === */

Historico criar_historico(void) {
    Historico h = {NULL, NULL, 0};
    return h;
}

// Insere uma fatia de execucao no final da lista em O(1)
int adicionar_fatia(Historico *h, int idProcesso, int inicio, int fim) {
    if (h == NULL) return 0;
    NoFatia *novo = malloc(sizeof(NoFatia));
    if (novo == NULL) return 0;

    novo->idProcesso = idProcesso;
    novo->inicio = inicio;
    novo->fim = fim;
    novo->prox = NULL;

    if (h->inicio == NULL) h->inicio = novo;
    else h->fim->prox = novo;

    h->fim = novo;
    h->tamanho++;
    return 1;
}

void limpar_historico(Historico *h) {
    if (h == NULL) return;
    while (h->inicio != NULL) {
        NoFatia *aux = h->inicio;
        h->inicio = h->inicio->prox;
        free(aux);
    }
    h->fim = NULL;
    h->tamanho = 0;
}

/* === 4. Algoritmo Round Robin === */

// Enfileira todos os processos que ja chegaram ate 'tempoAtual'
static int enfileirar_chegadas(Processo *p, int tam, int tempoAtual, int *prox, Fila *fila) {
    while (*prox < tam && p[*prox].tempoChegada <= tempoAtual) {
        if (!enfileirar(fila, *prox)) return 0;
        (*prox)++;
    }
    return 1;
}

int executar_round_robin(Processo *processos, int tam, int quantum,
                         Historico *historico, MetricasGerais *metricas) {
    if (processos == NULL || historico == NULL || metricas == NULL || tam <= 0 || quantum <= 0)
        return 0;

    for (int i = 0; i < tam; i++) {
        if (processos[i].tempoChegada < 0 || processos[i].duracao <= 0) return 0;
        processos[i] = criar_processo(processos[i].id, processos[i].tempoChegada,
                                      processos[i].duracao, processos[i].prioridade);
    }

    *historico = criar_historico();
    ordenar_por_chegada(processos, tam);

    Fila fila = criar_fila();
    int tempoAtual = 0, concluidos = 0, proxChegada = 0;

    if (!enfileirar_chegadas(processos, tam, tempoAtual, &proxChegada, &fila)) goto erro;

    // Laco principal: roda ate todos os processos terminarem
    while (concluidos < tam) {
        // Sem processo pronto: registra CPU ociosa (-1) e avanca para a proxima chegada
        if (ehvazia(&fila)) {
            int inicioOcioso = tempoAtual;
            tempoAtual = processos[proxChegada].tempoChegada;
            if (!adicionar_fatia(historico, -1, inicioOcioso, tempoAtual) ||
                !enfileirar_chegadas(processos, tam, tempoAtual, &proxChegada, &fila))
                goto erro;
            continue;
        }

        int idx;
        desenfileirar(&fila, &idx);
        Processo *p = &processos[idx];

        // Primeira vez na CPU (usado no Response Time)
        if (p->tempoInicio == -1) p->tempoInicio = tempoAtual;

        // Executa no maximo 'quantum' ou o que falta para terminar
        int fatia = (p->tempoRestante < quantum) ? p->tempoRestante : quantum;
        int inicioFatia = tempoAtual;
        tempoAtual += fatia;
        p->tempoRestante -= fatia;

        if (!adicionar_fatia(historico, p->id, inicioFatia, tempoAtual)) goto erro;

        // Desempate: processos que chegaram ate agora entram ANTES da preempcao voltar
        if (!enfileirar_chegadas(processos, tam, tempoAtual, &proxChegada, &fila)) goto erro;

        if (p->tempoRestante == 0) {
            p->tempoTermino = tempoAtual;
            p->tempoRetorno = p->tempoTermino - p->tempoChegada;
            p->tempoEspera = p->tempoRetorno - p->duracao;
            p->tempoResposta = p->tempoInicio - p->tempoChegada;
            concluidos++;
        } else if (!enfileirar(&fila, idx)) {
            goto erro;
        }
    }

    limpar_fila(&fila);
    ordenar_por_id(processos, tam);

    double somaEspera = 0.0, somaRetorno = 0.0, somaResposta = 0.0;
    for (int i = 0; i < tam; i++) {
        somaEspera += processos[i].tempoEspera;
        somaRetorno += processos[i].tempoRetorno;
        somaResposta += processos[i].tempoResposta;
    }

    metricas->mediaEspera = somaEspera / tam;
    metricas->mediaRetorno = somaRetorno / tam;
    metricas->mediaResposta = somaResposta / tam;
    metricas->tempoTotal = tempoAtual;
    metricas->totalProcessos = tam;
    metricas->vazao = (tempoAtual > 0) ? ((double)tam / tempoAtual) : 0.0;
    return 1;

erro:
    limpar_fila(&fila);
    limpar_historico(historico);
    return 0;
}
