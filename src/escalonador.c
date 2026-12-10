#include <stddef.h>
#include "escalonador.h"
#include "fila.h"

int executar_round_robin(Processo *processos, int n, int quantum,
                         HistoricoExecucao *historico, MetricasGerais *metricas) {
    if (processos == NULL || historico == NULL || metricas == NULL || n <= 0 || quantum <= 0) {
        return 0;
    }

    for (int i = 0; i < n; i++) {
        if (processos[i].tempoChegada < 0 || processos[i].duracao <= 0) {
            return 0;
        }
    }

    historico_inicializar(historico);

    for (int i = 0; i < n; i++) {
        processos[i].tempoRestante = processos[i].duracao;
        processos[i].tempoInicio = -1;
        processos[i].tempoTermino = 0;
        processos[i].tempoRetorno = 0;
        processos[i].tempoEspera = 0;
        processos[i].tempoResposta = 0;
    }

    processo_ordenar_por_chegada(processos, n);

    FilaCircular fila;
    if (!fila_criar(&fila, n)) {
        return 0;
    }

    int tempoAtual = 0;
    int concluidos = 0;
    int proxChegada = 0;

    if (processos[0].tempoChegada > 0) {
        if (!historico_adicionar(historico, -1, 0, processos[0].tempoChegada)) {
            fila_liberar(&fila);
            historico_liberar(historico);
            return 0;
        }
        tempoAtual = processos[0].tempoChegada;
    }

    while (proxChegada < n && processos[proxChegada].tempoChegada <= tempoAtual) {
        fila_enfileirar(&fila, proxChegada);
        proxChegada++;
    }

    while (concluidos < n) {
        if (fila_vazia(&fila)) {
            int inicioOcioso = tempoAtual;
            tempoAtual = processos[proxChegada].tempoChegada;

            if (!historico_adicionar(historico, -1, inicioOcioso, tempoAtual)) {
                fila_liberar(&fila);
                historico_liberar(historico);
                return 0;
            }

            while (proxChegada < n && processos[proxChegada].tempoChegada <= tempoAtual) {
                fila_enfileirar(&fila, proxChegada);
                proxChegada++;
            }
            continue;
        }

        int idx = 0;
        fila_desenfileirar(&fila, &idx);
        Processo *p = &processos[idx];

        if (p->tempoInicio == -1) {
            p->tempoInicio = tempoAtual;
        }

        int fatia = (p->tempoRestante < quantum) ? p->tempoRestante : quantum;
        int inicioFatia = tempoAtual;
        tempoAtual += fatia;
        p->tempoRestante -= fatia;

        if (!historico_adicionar(historico, p->id, inicioFatia, tempoAtual)) {
            fila_liberar(&fila);
            historico_liberar(historico);
            return 0;
        }

        // Desempate: processos que chegaram ate o fim desta fatia entram na fila
        // antes do processo atual retornar ao final da fila de prontos.
        while (proxChegada < n && processos[proxChegada].tempoChegada <= tempoAtual) {
            fila_enfileirar(&fila, proxChegada);
            proxChegada++;
        }

        if (p->tempoRestante == 0) {
            p->tempoTermino = tempoAtual;
            p->tempoRetorno = p->tempoTermino - p->tempoChegada;
            p->tempoEspera = p->tempoRetorno - p->duracao;
            p->tempoResposta = p->tempoInicio - p->tempoChegada;
            concluidos++;
        } else {
            fila_enfileirar(&fila, idx);
        }
    }

    fila_liberar(&fila);
    processo_ordenar_por_id(processos, n);

    double somaEspera = 0.0;
    double somaRetorno = 0.0;
    double somaResposta = 0.0;

    for (int i = 0; i < n; i++) {
        somaEspera += processos[i].tempoEspera;
        somaRetorno += processos[i].tempoRetorno;
        somaResposta += processos[i].tempoResposta;
    }

    metricas->mediaEspera = somaEspera / (double)n;
    metricas->mediaRetorno = somaRetorno / (double)n;
    metricas->mediaResposta = somaResposta / (double)n;
    metricas->tempoTotal = tempoAtual;
    metricas->totalProcessos = n;
    metricas->vazao = (tempoAtual > 0) ? ((double)n / (double)tempoAtual) : 0.0;

    return 1;
}
