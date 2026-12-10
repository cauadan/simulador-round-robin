#ifndef ESCALONADOR_H
#define ESCALONADOR_H

/* === 1. Processo e Ordenacao === */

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

/* === 2. Fila Circular Encadeada (Fila de Prontos) === */

// No da fila circular (guarda o indice do processo no vetor)
typedef struct NoFila {
    int indice;
    struct NoFila *prox;
} NoFila;

// Fila circular usada como fila de prontos no Round Robin (fim->prox aponta para inicio)
typedef struct Fila {
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} Fila;

Fila criar_fila(void);
int ehvazia(Fila *f);
int tamanho_fila(Fila *f);
int enfileirar(Fila *f, int indice);
int desenfileirar(Fila *f, int *saida);
void limpar_fila(Fila *f);

/* === 3. Lista Encadeada de Historico (Diagrama de Gantt) === */

// Cada no representa uma fatia de execucao da CPU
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

/* === 4. Algoritmo Round Robin === */

// Executa o algoritmo Round Robin e preenche as metricas e o historico de execucao.
// Retorna 1 em sucesso ou 0 se algum parametro de entrada for invalido.
int executar_round_robin(Processo *processos, int tam, int quantum,
                         Historico *historico, MetricasGerais *metricas);

#endif
