#ifndef HISTORICO_H
#define HISTORICO_H

// Cada no representa uma fatia de execucao da CPU (bloco do diagrama de Gantt)
typedef struct NoFatia {
    int idProcesso; // > 0 para processo (P1, P2...); -1 indica CPU ociosa
    int inicio;
    int fim;
    struct NoFatia *prox;
} NoFatia;

// Lista encadeada simples com ponteiro 'fim' para inserir novas fatias em O(1)
typedef struct Historico {
    NoFatia *inicio;
    NoFatia *fim;
    int tamanho;
} Historico;

Historico criar_historico(void);

int adicionar_fatia(Historico *h, int idProcesso, int inicio, int fim);

void limpar_historico(Historico *h);

#endif
