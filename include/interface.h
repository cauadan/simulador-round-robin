#ifndef INTERFACE_H
#define INTERFACE_H

#include "processo.h"
#include "historico.h"

int ler_inteiro(const char *mensagem, int minimo);
Processo *ler_processos_manual(int *quantidade, int *quantum);
Processo *carregar_exemplo_padrao(int *quantidade, int *quantum);

void exibir_ordem_execucao(const HistoricoExecucao *historico);
void exibir_gantt_texto(const HistoricoExecucao *historico);
void exibir_tabela_metricas(const Processo *processos, int n);
void exibir_metricas_gerais(const MetricasGerais *metricas, int quantum);

#endif
