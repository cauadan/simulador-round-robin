#ifndef ESCALONADOR_H
#define ESCALONADOR_H

#include "processo.h"
#include "historico.h"

// Executa o algoritmo Round Robin e preenche as metricas e o historico de execucao.
// Retorna 1 em sucesso ou 0 se algum parametro de entrada for invalido.
int executar_round_robin(Processo *processos, int tam, int quantum,
                         Historico *historico, MetricasGerais *metricas);

#endif
