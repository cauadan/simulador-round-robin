#include <stddef.h>
#include "escalonador.h"
#include "fila.h"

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
