#ifndef HISTORICO_H
#define HISTORICO_H

// Lista encadeada simples para guardar cada fatia de execucao da CPU (Gantt).
typedef struct NoFatia {
    int idProcesso; // > 0 para processo; -1 indica CPU ociosa
    int inicio;
    int fim;
    struct NoFatia *prox;
} NoFatia;

typedef struct {
    NoFatia *inicio;
    NoFatia *fim;
    int quantidade;
} HistoricoExecucao;

void historico_inicializar(HistoricoExecucao *h);
int historico_adicionar(HistoricoExecucao *h, int idProcesso, int inicio, int fim);
void historico_liberar(HistoricoExecucao *h);

#endif
