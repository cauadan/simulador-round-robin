#include <stddef.h>
#include <stdlib.h>
#include "escalonador.h"

/* =====================================================================
 * 1. Processo e Ordenacao (Insertion Sort)
 * ===================================================================== */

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

/* =====================================================================
 * 2. Fila Circular Encadeada (Fila de Prontos)
 * ===================================================================== */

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

/* =====================================================================
 * 3. Lista Encadeada de Historico (Diagrama de Gantt)
 * ===================================================================== */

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

/* =====================================================================
 * 4. Algoritmo Round Robin
 * ===================================================================== */

int executar_round_robin(Processo *processos, int tam, int quantum,
                         Historico *historico, MetricasGerais *metricas) {
    if (processos == NULL || historico == NULL || metricas == NULL || tam <= 0 || quantum <= 0) {
        return 0;
    }

    // Valida se todos os processos possuem chegada >= 0 e duracao > 0
    for (int i = 0; i < tam; i++) {
        if (processos[i].tempoChegada < 0 || processos[i].duracao <= 0) {
            return 0;
        }
    }

    // Inicializa o historico e reinicia os campos de controle de cada processo
    *historico = criar_historico();
    for (int i = 0; i < tam; i++) {
        processos[i].tempoRestante = processos[i].duracao;
        processos[i].tempoInicio = -1;
        processos[i].tempoTermino = 0;
        processos[i].tempoRetorno = 0;
        processos[i].tempoEspera = 0;
        processos[i].tempoResposta = 0;
    }

    // Ordena os processos por tempo de chegada (desempate por menor id)
    ordenar_por_chegada(processos, tam);

    Fila fila = criar_fila();
    int tempoAtual = 0;
    int concluidos = 0;
    int proxChegada = 0;

    // Se o primeiro processo so chega depois de t = 0, a CPU fica ociosa nesse inicio
    if (processos[0].tempoChegada > 0) {
        if (!adicionar_fatia(historico, -1, 0, processos[0].tempoChegada)) {
            limpar_fila(&fila);
            limpar_historico(historico);
            return 0;
        }
        tempoAtual = processos[0].tempoChegada;
    }

    // Coloca na fila de prontos todos os processos que ja chegaram no instante inicial
    while (proxChegada < tam && processos[proxChegada].tempoChegada <= tempoAtual) {
        if (!enfileirar(&fila, proxChegada)) {
            limpar_fila(&fila);
            limpar_historico(historico);
            return 0;
        }
        proxChegada++;
    }

    // Laco principal do Round Robin: roda ate todos os processos terminarem
    while (concluidos < tam) {
        // Caso nao haja nenhum processo pronto, avanca o relogio para a proxima chegada
        if (ehvazia(&fila)) {
            int inicioOcioso = tempoAtual;
            tempoAtual = processos[proxChegada].tempoChegada;

            if (!adicionar_fatia(historico, -1, inicioOcioso, tempoAtual)) {
                limpar_fila(&fila);
                limpar_historico(historico);
                return 0;
            }

            while (proxChegada < tam && processos[proxChegada].tempoChegada <= tempoAtual) {
                if (!enfileirar(&fila, proxChegada)) {
                    limpar_fila(&fila);
                    limpar_historico(historico);
                    return 0;
                }
                proxChegada++;
            }
            continue;
        }

        // Retira o proximo processo da frente da fila circular
        int idx;
        desenfileirar(&fila, &idx);
        Processo *p = &processos[idx];

        // Primeira vez que o processo recebe a CPU (usado para calcular Response Time)
        if (p->tempoInicio == -1) {
            p->tempoInicio = tempoAtual;
        }

        // Executa por no maximo 'quantum' ou pelo tempo restante se for menor
        int fatia = (p->tempoRestante < quantum) ? p->tempoRestante : quantum;
        int inicioFatia = tempoAtual;
        tempoAtual += fatia;
        p->tempoRestante -= fatia;

        if (!adicionar_fatia(historico, p->id, inicioFatia, tempoAtual)) {
            limpar_fila(&fila);
            limpar_historico(historico);
            return 0;
        }

        // Desempate: quem chegou ate o fim desta fatia entra na fila de prontos
        // ANTES do processo atual retornar para o final da fila
        while (proxChegada < tam && processos[proxChegada].tempoChegada <= tempoAtual) {
            if (!enfileirar(&fila, proxChegada)) {
                limpar_fila(&fila);
                limpar_historico(historico);
                return 0;
            }
            proxChegada++;
        }

        if (p->tempoRestante == 0) {
            // Processo concluido: calcula as 4 metricas individuais do enunciado
            p->tempoTermino = tempoAtual;
            p->tempoRetorno = p->tempoTermino - p->tempoChegada;
            p->tempoEspera = p->tempoRetorno - p->duracao;
            p->tempoResposta = p->tempoInicio - p->tempoChegada;
            concluidos++;
        } else {
            // Ainda falta tempo: sofre preempcao e volta para o fim da fila circular
            if (!enfileirar(&fila, idx)) {
                limpar_fila(&fila);
                limpar_historico(historico);
                return 0;
            }
        }
    }

    limpar_fila(&fila);

    // Reordena por id (P1, P2, ...) para a tabela final ficar organizada
    ordenar_por_id(processos, tam);

    // Calcula as metricas gerais (medias e vazao)
    double somaEspera = 0.0;
    double somaRetorno = 0.0;
    double somaResposta = 0.0;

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
}
