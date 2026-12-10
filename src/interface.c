#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "interface.h"

#define LARGURA_CELULA 8
#define FATIAS_POR_LINHA 8

// Le um inteiro validado usando fgets + sscanf (evita loop infinito se digitar letras)
int ler_inteiro(const char *mensagem, int minimo) {
    char linha[128];
    int valor;
    char extra;

    while (1) {
        printf("%s", mensagem);
        fflush(stdout);

        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            return -1; // Fim da entrada (EOF)
        }

        // Descarta o restante da linha caso o usuario tenha digitado mais que o buffer
        if (strchr(linha, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }

        char *ptr = linha;
        // Ignora BOM UTF-8 caso a entrada venha de pipe ou arquivo no Windows
        if ((unsigned char)ptr[0] == 0xEF &&
            (unsigned char)ptr[1] == 0xBB &&
            (unsigned char)ptr[2] == 0xBF) {
            ptr += 3;
        }

        // sscanf retorna 1 apenas quando ha exatamente um inteiro (sem texto sobrando)
        if (sscanf(ptr, " %d %c", &valor, &extra) == 1 && valor >= minimo) {
            return valor;
        }

        printf("Valor invalido. Informe um numero inteiro >= %d.\n", minimo);
    }
}

// Le os processos manualmente pelo teclado e aloca o vetor dinamicamente
Processo *ler_processos_manual(int *tam, int *quantum) {
    if (tam == NULL || quantum == NULL) return NULL;

    int n = ler_inteiro("\nQuantidade de processos: ", 1);
    if (n < 1) return NULL;

    Processo *lista = malloc(n * sizeof(Processo));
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
        lista[i] = criar_processo(i + 1, chegada, duracao, 0);
    }

    int q = ler_inteiro("\nInforme o valor do quantum (>= 1): ", 1);
    if (q < 1) {
        free(lista);
        return NULL;
    }

    *tam = n;
    *quantum = q;
    return lista;
}

// Carrega o exemplo de demonstracao usado na documentacao (4 processos, quantum = 2)
Processo *carregar_exemplo_padrao(int *tam, int *quantum) {
    if (tam == NULL || quantum == NULL) return NULL;

    int n = 4;
    Processo *lista = malloc(n * sizeof(Processo));
    if (lista == NULL) return NULL;

    lista[0] = criar_processo(1, 0, 5, 0);
    lista[1] = criar_processo(2, 1, 3, 0);
    lista[2] = criar_processo(3, 2, 1, 0);
    lista[3] = criar_processo(4, 4, 4, 0);

    *tam = n;
    *quantum = 2;
    return lista;
}

// Percorre a lista encadeada de historico e imprime a sequencia de execucao
void exibir_ordem_execucao(Historico *historico) {
    if (historico == NULL || historico->inicio == NULL) return;

    printf("\nOrdem de execucao:\n");
    NoFatia *aux = historico->inicio;
    while (aux != NULL) {
        if (aux->idProcesso == -1) {
            printf("OCIOSO [%d-%d]", aux->inicio, aux->fim);
        } else {
            printf("P%d [%d-%d]", aux->idProcesso, aux->inicio, aux->fim);
        }

        if (aux->prox != NULL) {
            printf(" -> ");
        }
        aux = aux->prox;
    }
    printf("\n");
}

static void imprimir_borda(int qtd) {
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
    int esq = (LARGURA_CELULA - len) / 2;
    int dir = LARGURA_CELULA - len - esq;
    printf("%*s%s%*s", esq, "", rotulo, dir, "");
}

// Desenha o diagrama de Gantt em texto no terminal, quebrando em blocos de ate 8 fatias
void exibir_gantt_texto(Historico *historico) {
    if (historico == NULL || historico->inicio == NULL) return;

    printf("\nDiagrama de Gantt:\n");

    NoFatia *blocoInicio = historico->inicio;
    while (blocoInicio != NULL) {
        int qtd = 0;
        NoFatia *aux = blocoInicio;
        while (aux != NULL && qtd < FATIAS_POR_LINHA) {
            qtd++;
            aux = aux->prox;
        }

        imprimir_borda(qtd);

        aux = blocoInicio;
        for (int i = 0; i < qtd; i++) {
            char rotulo[16];
            if (aux->idProcesso == -1) {
                snprintf(rotulo, sizeof(rotulo), "OCIOSO");
            } else {
                snprintf(rotulo, sizeof(rotulo), "P%d", aux->idProcesso);
            }
            printf("|");
            imprimir_rotulo_centralizado(rotulo);
            aux = aux->prox;
        }
        printf("|\n");

        imprimir_borda(qtd);

        // Imprime os instantes de tempo alinhados exatamente sob cada divisoria '|'
        aux = blocoInicio;
        int ultimoFim = 0;
        for (int i = 0; i < qtd; i++) {
            printf("%-*d", LARGURA_CELULA + 1, aux->inicio);
            ultimoFim = aux->fim;
            aux = aux->prox;
        }
        printf("%d\n", ultimoFim);

        blocoInicio = aux;
        if (blocoInicio != NULL) {
            printf("\n");
        }
    }
}

void exibir_tabela_metricas(Processo *processos, int tam) {
    if (processos == NULL || tam <= 0) return;

    printf("\nTabela de Metricas por Processo:\n");
    printf("+------+---------+---------+--------------+---------------+-------------+---------------+\n");
    printf("|  ID  | Chegada | Duracao | Termino (CT) | Retorno (TAT) | Espera (WT) | Resposta (RT) |\n");
    printf("+------+---------+---------+--------------+---------------+-------------+---------------+\n");

    for (int i = 0; i < tam; i++) {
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

void exibir_metricas_gerais(MetricasGerais *metricas, int quantum) {
    if (metricas == NULL) return;

    printf("\nMetricas Gerais (Quantum = %d):\n", quantum);
    printf("- Tempo medio de espera (Average Waiting Time)  : %.2f\n", metricas->mediaEspera);
    printf("- Tempo medio de retorno (Average Turnaround)   : %.2f\n", metricas->mediaRetorno);
    printf("- Tempo medio de resposta (Average Response)    : %.2f\n", metricas->mediaResposta);
    printf("- Vazao (Throughput)                            : %.4f processos/u.t. (%d processos em %d u.t.)\n",
           metricas->vazao,
           metricas->totalProcessos,
           metricas->tempoTotal);
}
