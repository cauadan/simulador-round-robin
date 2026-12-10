#ifndef INTERFACE_H
#define INTERFACE_H

#include "processo.h"
#include "historico.h"

int ler_inteiro(const char *mensagem, int minimo);

Processo *ler_processos_manual(int *tam, int *quantum);

Processo *carregar_exemplo_padrao(int *tam, int *quantum);

void exibir_ordem_execucao(Historico *historico);

void exibir_gantt_texto(Historico *historico);

void exibir_tabela_metricas(Processo *processos, int tam);

void exibir_metricas_gerais(MetricasGerais *metricas, int quantum);

#endif
