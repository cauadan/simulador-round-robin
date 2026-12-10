#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "interface.h"

#define LARGURA_CELULA 8
#define FATIAS_POR_LINHA 8

int ler_inteiro(const char *mensagem, int minimo) {
    char buffer[128];

    while (1) {
        printf("%s", mensagem);
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return -1;
        }

        // Descarta o restante da linha caso o usuario digite mais que o buffer
        if (strchr(buffer, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }

        char *ptr = buffer;
        // Ignora BOM UTF-8 caso a entrada venha redirecionada de arquivo ou pipe no Windows
        if ((unsigned char)ptr[0] == 0xEF &&
            (unsigned char)ptr[1] == 0xBB &&
            (unsigned char)ptr[2] == 0xBF) {
            ptr += 3;
        }
        while (isspace((unsigned char)*ptr)) {
            ptr++;
        }

        if (*ptr == '\0') {
            printf("Entrada vazia. Informe um numero inteiro >= %d.\n", minimo);
            continue;
        }

        errno = 0;
        char *fim = NULL;
        long valor = strtol(ptr, &fim, 10);

        while (fim != NULL && isspace((unsigned char)*fim)) {
            fim++;
        }

        if (errno == ERANGE || valor < minimo || valor > INT_MAX || (fim != NULL && *fim != '\0')) {
            printf("Valor invalido. Informe um numero inteiro >= %d.\n", minimo);
            continue;
        }

        return (int)valor;
    }
}

Processo *ler_processos_manual(int *quantidade, int *quantum) {
    if (quantidade == NULL || quantum == NULL) {
        return NULL;
    }

    int n = ler_inteiro("\nQuantidade de processos: ", 1);
    if (n < 1) {
        return NULL;
    }

    Processo *lista = (Processo *)malloc((size_t)n * sizeof(Processo));
    if (lista == NULL) {
        printf("Erro ao alocar memoria para os processos.\n");
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Processo P%d ---\n", i + 1);
        int chegada = ler_inteiro("Tempo de chegada (>= 0): ", 0);
        if (chegada < 0) {
            free(lista);
            return NULL;
        }

        int duracao = ler_inteiro("Duracao / Burst Time (>= 1): ", 1);
        if (duracao < 1) {
            free(lista);
            return NULL;
        }

        // Prioridade nao e usada no Round Robin; mantida em 0 conforme struct padrao
        processo_inicializar(&lista[i], i + 1, chegada, duracao, 0);
    }

    int q = ler_inteiro("\nInforme o valor do quantum (>= 1): ", 1);
    if (q < 1) {
        free(lista);
        return NULL;
    }

    *quantidade = n;
    *quantum = q;
    return lista;
}

Processo *carregar_exemplo_padrao(int *quantidade, int *quantum) {
    if (quantidade == NULL || quantum == NULL) {
        return NULL;
    }

    int n = 4;
    Processo *lista = (Processo *)malloc((size_t)n * sizeof(Processo));
    if (lista == NULL) {
        return NULL;
    }

    processo_inicializar(&lista[0], 1, 0, 5, 0);
    processo_inicializar(&lista[1], 2, 1, 3, 0);
    processo_inicializar(&lista[2], 3, 2, 1, 0);
    processo_inicializar(&lista[3], 4, 4, 4, 0);

    *quantidade = n;
    *quantum = 2;
    return lista;
}

void exibir_ordem_execucao(const HistoricoExecucao *historico) {
    if (historico == NULL || historico->inicio == NULL) {
        return;
    }

    printf("\nOrdem de execucao:\n");
    const NoFatia *atual = historico->inicio;
    while (atual != NULL) {
        if (atual->idProcesso == -1) {
            printf("OCIOSO [%d-%d]", atual->inicio, atual->fim);
        } else {
            printf("P%d [%d-%d]", atual->idProcesso, atual->inicio, atual->fim);
        }

        if (atual->prox != NULL) {
            printf(" -> ");
        }
        atual = atual->prox;
    }
    printf("\n");
}

static void imprimir_linha_borda(int qtd) {
    for (int i = 0; i < qtd; i++) {
        printf("+--------");
    }
    printf("+\n");
}

static void imprimir_rotulo_centralizado(const char *rotulo) {
    int len = (int)strlen(rotulo);
    if (len >= LARGURA_CELULA) {
        printf("%.*s", LARGURA_CELULA, rotulo);
        return;
    }
    int espacosEsq = (LARGURA_CELULA - len) / 2;
    int espacosDir = LARGURA_CELULA - len - espacosEsq;
    printf("%*s%s%*s", espacosEsq, "", rotulo, espacosDir, "");
}

void exibir_gantt_texto(const HistoricoExecucao *historico) {
    if (historico == NULL || historico->inicio == NULL) {
        return;
    }

    printf("\nDiagrama de Gantt:\n");

    const NoFatia *blocoInicio = historico->inicio;
    while (blocoInicio != NULL) {
        int qtd = 0;
        const NoFatia *cursor = blocoInicio;
        while (cursor != NULL && qtd < FATIAS_POR_LINHA) {
            qtd++;
            cursor = cursor->prox;
        }

        imprimir_linha_borda(qtd);

        // Linha com os identificadores das fatias
        cursor = blocoInicio;
        for (int i = 0; i < qtd; i++) {
            char rotulo[16];
            if (cursor->idProcesso == -1) {
                snprintf(rotulo, sizeof(rotulo), "OCIOSO");
            } else {
                snprintf(rotulo, sizeof(rotulo), "P%d", cursor->idProcesso);
            }
            printf("|");
            imprimir_rotulo_centralizado(rotulo);
            cursor = cursor->prox;
        }
        printf("|\n");

        imprimir_linha_borda(qtd);

        // Linha com os instantes de tempo alinhados sob cada divisoria '|'
        cursor = blocoInicio;
        int ultimoFim = 0;
        for (int i = 0; i < qtd; i++) {
            printf("%-*d", LARGURA_CELULA + 1, cursor->inicio);
            ultimoFim = cursor->fim;
            cursor = cursor->prox;
        }
        printf("%d\n", ultimoFim);

        blocoInicio = cursor;
        if (blocoInicio != NULL) {
            printf("\n");
        }
    }
}

void exibir_tabela_metricas(const Processo *processos, int n) {
    if (processos == NULL || n <= 0) {
        return;
    }

    printf("\nTabela de Metricas por Processo:\n");
    printf("+------+---------+---------+--------------+---------------+-------------+---------------+\n");
    printf("|  ID  | Chegada | Duracao | Termino (CT) | Retorno (TAT) | Espera (WT) | Resposta (RT) |\n");
    printf("+------+---------+---------+--------------+---------------+-------------+---------------+\n");

    for (int i = 0; i < n; i++) {
        printf("| P%-3d | %7d | %7d | %12d | %13d | %11d | %13d |\n",
               processos[i].id,
               processos[i].tempoChegada,
               processos[i].duracao,
               processos[i].tempoTermino,
               processos[i].tempoRetorno,
               processos[i].tempoEspera,
               processos[i].tempoResposta);
    }

    printf("+------+---------+---------+--------------+---------------+-------------+---------------+\n");
}

void exibir_metricas_gerais(const MetricasGerais *metricas, int quantum) {
    if (metricas == NULL) {
        return;
    }

    printf("\nMetricas Gerais (Quantum = %d):\n", quantum);
    printf("- Tempo medio de espera (Average Waiting Time)  : %.2f\n", metricas->mediaEspera);
    printf("- Tempo medio de retorno (Average Turnaround)   : %.2f\n", metricas->mediaRetorno);
    printf("- Tempo medio de resposta (Average Response)    : %.2f\n", metricas->mediaResposta);
    printf("- Vazao (Throughput)                            : %.4f processos/u.t. (%d processos em %d u.t.)\n",
           metricas->vazao,
           metricas->totalProcessos,
           metricas->tempoTotal);
}
