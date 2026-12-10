#ifndef ESCALONADOR_H
#define ESCALONADOR_H

#include "processo.h"
#include "historico.h"

/*
 * Executa a simulacao Round Robin sobre o vetor de processos.
 * Inicializa 'historico' internamente; cabe ao chamador chamar historico_liberar().
 * Retorna 1 em sucesso ou 0 se algum parametro de entrada for invalido.
 */
int executar_round_robin(Processo *processos, int n, int quantum,
                         HistoricoExecucao *historico, MetricasGerais *metricas);

#endif
