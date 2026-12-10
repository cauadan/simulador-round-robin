#ifndef PROCESSO_H
#define PROCESSO_H

typedef struct {
    int id;            // Identificador do processo
    int tempoChegada;  // Instante de chegada
    int duracao;       // Tempo total de CPU (burst time)
    int prioridade;    // Menor valor = maior prioridade (nao usada no Round Robin)
    int tempoRestante; // Tempo de execucao restante

    int tempoInicio;   // Primeiro instante de execucao (-1 se ainda nao executou)
    int tempoTermino;  // Completion Time
    int tempoRetorno;  // Turnaround Time
    int tempoEspera;   // Waiting Time
    int tempoResposta; // Response Time
} Processo;

typedef struct {
    double mediaEspera;
    double mediaRetorno;
    double mediaResposta;
    double vazao;
    int tempoTotal;
    int totalProcessos;
} MetricasGerais;

void processo_inicializar(Processo *p, int id, int tempoChegada, int duracao, int prioridade);
void processo_ordenar_por_chegada(Processo *lista, int n);
void processo_ordenar_por_id(Processo *lista, int n);

#endif
