#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "escalonador.h"
#include "historico.h"
#include "interface.h"
#include "processo.h"

static void executar_e_exibir(Processo *processos, int n, int quantum) {
    HistoricoExecucao historico;
    MetricasGerais metricas;

    if (!executar_round_robin(processos, n, quantum, &historico, &metricas)) {
        printf("\nErro ao executar a simulacao. Verifique os dados informados.\n");
        return;
    }

    exibir_ordem_execucao(&historico);
    exibir_gantt_texto(&historico);
    exibir_tabela_metricas(processos, n);
    exibir_metricas_gerais(&metricas, quantum);

    historico_liberar(&historico);
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    while (1) {
        printf("\n==============================================\n");
        printf("  Simulador de Escalonamento - Round Robin\n");
        printf("  IFAC - Estrutura de Dados (Grupo 2)\n");
        printf("==============================================\n");
        printf("1. Inserir processos manualmente e simular\n");
        printf("2. Executar exemplo de demonstracao (4 processos, quantum = 2)\n");
        printf("0. Sair\n");

        int opcao = ler_inteiro("Escolha uma opcao: ", 0);
        if (opcao <= 0) {
            printf("Encerrando simulador.\n");
            break;
        }

        if (opcao == 1) {
            int n = 0;
            int quantum = 0;
            Processo *processos = ler_processos_manual(&n, &quantum);
            if (processos == NULL) {
                printf("Entrada interrompida. Encerrando simulador.\n");
                break;
            }
            executar_e_exibir(processos, n, quantum);
            free(processos);
        } else if (opcao == 2) {
            int n = 0;
            int quantum = 0;
            Processo *processos = carregar_exemplo_padrao(&n, &quantum);
            if (processos == NULL) {
                printf("Erro ao carregar exemplo padrao.\n");
                continue;
            }
            printf("\nExecutando exemplo padrao:\n");
            printf("P1(chegada=0, duracao=5), P2(chegada=1, duracao=3), "
                   "P3(chegada=2, duracao=1), P4(chegada=4, duracao=4) | Quantum = 2\n");
            executar_e_exibir(processos, n, quantum);
            free(processos);
        } else {
            printf("Opcao invalida. Escolha 0, 1 ou 2.\n");
        }
    }

    return 0;
}
