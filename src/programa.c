#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "programa.h"
#include "interface.h"
#include "escalonador.h"

// Exibe o menu principal no padrao das aulas de Estrutura de Dados
void menu(void) {
    printf("\n----------------------------------------------\n");
    printf("Simulador de Escalonamento - Round Robin\n");
    printf("IFAC - Estrutura de Dados (Grupo 2)\n");
    printf("----------------------------------------------\n");
    printf("1: Inserir processos manualmente e simular\n");
    printf("2: Executar exemplo de demonstracao (4 processos, quantum = 2)\n");
    printf("0: Sair\n");
}

// Chama o motor do Round Robin, exibe todos os resultados e libera a memoria do historico
void executar_e_exibir(Processo *processos, int tam, int quantum) {
    Historico historico;
    MetricasGerais metricas;

    if (!executar_round_robin(processos, tam, quantum, &historico, &metricas)) {
        printf("\nErro ao executar a simulacao. Verifique os dados informados.\n");
        return;
    }

    exibir_ordem_execucao(&historico);
    exibir_gantt_texto(&historico);
    exibir_tabela_metricas(processos, tam);
    exibir_metricas_gerais(&metricas, quantum);

    limpar_historico(&historico);
}

// Trata a opcao escolhida no menu; retorna 0 caso a entrada seja interrompida (EOF)
int processar(int op) {
    int tam = 0;
    int quantum = 0;
    Processo *processos = NULL;

    switch (op) {
        case 1:
            processos = ler_processos_manual(&tam, &quantum);
            if (processos == NULL) {
                return 0;
            }
            executar_e_exibir(processos, tam, quantum);
            free(processos); // Libera o vetor alocado dinamicamente na leitura
            break;

        case 2:
            processos = carregar_exemplo_padrao(&tam, &quantum);
            if (processos == NULL) {
                printf("Erro ao carregar exemplo padrao.\n");
                break;
            }
            printf("\nExecutando exemplo padrao:\n");
            printf("P1(chegada=0, duracao=5), P2(chegada=1, duracao=3), "
                   "P3(chegada=2, duracao=1), P4(chegada=4, duracao=4) | Quantum = 2\n");
            executar_e_exibir(processos, tam, quantum);
            free(processos);
            break;

        default:
            printf("Voce escolheu uma opcao invalida.\n");
            break;
    }

    return 1;
}

int main(void) {
#ifdef _WIN32
    // Garante acentuacao correta no terminal do Windows
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int opcao;

    menu();
    opcao = ler_inteiro("Escolha uma opcao: ", 0);

    while (opcao > 0) {
        if (!processar(opcao)) {
            break;
        }
        menu();
        opcao = ler_inteiro("Escolha uma opcao: ", 0);
    }

    printf("Voce saiu do simulador.\n");
    return 0;
}
