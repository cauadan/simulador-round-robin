#ifndef PROCESSO_H
#define PROCESSO_H

// Struct de cada processo (mantem os 5 campos recomendados no enunciado + metricas)
typedef struct Processo {
    int id;            // Identificador do processo (1, 2, 3...)
    int tempoChegada;  // Instante em que o processo chega no sistema
    int duracao;       // Tempo total de CPU necessario (burst time)
    int prioridade;    // Menor valor = maior prioridade (nao usada no Round Robin)
    int tempoRestante; // Quanto tempo de CPU ainda falta executar

    // Metricas calculadas durante e ao final da simulacao
    int tempoInicio;   // Primeiro instante em que recebeu a CPU (-1 se ainda nao iniciou)
    int tempoTermino;  // Completion Time (CT)
    int tempoRetorno;  // Turnaround Time (TAT = CT - tempoChegada)
    int tempoEspera;   // Waiting Time (WT = TAT - duracao)
    int tempoResposta; // Response Time (RT = tempoInicio - tempoChegada)
} Processo;

// Metricas gerais consolidadas ao final do escalonamento
typedef struct MetricasGerais {
    double mediaEspera;
    double mediaRetorno;
    double mediaResposta;
    double vazao;
    int tempoTotal;
    int totalProcessos;
} MetricasGerais;

Processo criar_processo(int id, int tempoChegada, int duracao, int prioridade);

void ordenar_por_chegada(Processo *v, int tam);

void ordenar_por_id(Processo *v, int tam);

#endif
