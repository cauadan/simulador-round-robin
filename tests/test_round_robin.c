#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "escalonador.h"
#include "fila.h"
#include "historico.h"
#include "processo.h"

static int quase_igual(double a, double b) {
    return fabs(a - b) < 1e-6;
}

static void verificar_fatia(NoFatia *no, int idEsperado, int inicioEsperado, int fimEsperado) {
    assert(no != NULL);
    assert(no->idProcesso == idEsperado);
    assert(no->inicio == inicioEsperado);
    assert(no->fim == fimEsperado);
}

static void test_fila_circular_encadeada(void) {
    Fila f = criar_fila();
    int val = -1;

    assert(ehvazia(&f) == 1);
    assert(tamanho_fila(&f) == 0);
    assert(desenfileirar(&f, &val) == 0);

    assert(enfileirar(&f, 10) == 1);
    assert(f.fim->prox == f.inicio); // Unico no aponta para si mesmo (circular)

    assert(enfileirar(&f, 20) == 1);
    assert(enfileirar(&f, 30) == 1);
    assert(tamanho_fila(&f) == 3);
    assert(f.fim->prox == f.inicio); // Ultimo no continua apontando para o inicio

    assert(desenfileirar(&f, &val) == 1 && val == 10);
    assert(f.fim->prox == f.inicio); // Circularidade mantida apos remocao
    assert(desenfileirar(&f, &val) == 1 && val == 20);
    assert(f.fim->prox == f.inicio);

    // Enfileira novamente apos remocoes
    assert(enfileirar(&f, 40) == 1);
    assert(enfileirar(&f, 50) == 1);
    assert(tamanho_fila(&f) == 3);
    assert(f.fim->prox == f.inicio);

    assert(desenfileirar(&f, &val) == 1 && val == 30);
    assert(desenfileirar(&f, &val) == 1 && val == 40);
    assert(desenfileirar(&f, &val) == 1 && val == 50);
    assert(ehvazia(&f) == 1);
    assert(f.inicio == NULL && f.fim == NULL);

    limpar_fila(&f);
    printf("[OK] test_fila_circular_encadeada\n");
}

static void test_historico_encadeado(void) {
    Historico h = criar_historico();
    assert(h.inicio == NULL && h.fim == NULL && h.tamanho == 0);

    assert(adicionar_fatia(&h, 1, 0, 2) == 1);
    assert(adicionar_fatia(&h, 2, 2, 4) == 1);
    assert(adicionar_fatia(&h, -1, 4, 6) == 1);
    assert(h.tamanho == 3);

    NoFatia *no = h.inicio;
    verificar_fatia(no, 1, 0, 2);
    no = no->prox;
    verificar_fatia(no, 2, 2, 4);
    no = no->prox;
    verificar_fatia(no, -1, 4, 6);
    assert(no->prox == NULL);

    limpar_historico(&h);
    assert(h.inicio == NULL && h.fim == NULL && h.tamanho == 0);
    printf("[OK] test_historico_encadeado\n");
}

static void test_ordenacao_chegada_e_desempate_id(void) {
    Processo lista[4];
    lista[0] = criar_processo(3, 2, 5, 0);
    lista[1] = criar_processo(2, 0, 3, 0);
    lista[2] = criar_processo(1, 2, 4, 0);
    lista[3] = criar_processo(4, 0, 1, 0);

    ordenar_por_chegada(lista, 4);

    assert(lista[0].id == 2 && lista[0].tempoChegada == 0);
    assert(lista[1].id == 4 && lista[1].tempoChegada == 0);
    assert(lista[2].id == 1 && lista[2].tempoChegada == 2);
    assert(lista[3].id == 3 && lista[3].tempoChegada == 2);

    ordenar_por_id(lista, 4);
    assert(lista[0].id == 1);
    assert(lista[1].id == 2);
    assert(lista[2].id == 3);
    assert(lista[3].id == 4);

    printf("[OK] test_ordenacao_chegada_e_desempate_id\n");
}

static void test_round_robin_exemplo_padrao(void) {
    Processo p[4];
    p[0] = criar_processo(1, 0, 5, 0);
    p[1] = criar_processo(2, 1, 3, 0);
    p[2] = criar_processo(3, 2, 1, 0);
    p[3] = criar_processo(4, 4, 4, 0);

    Historico h;
    MetricasGerais m;
    assert(executar_round_robin(p, 4, 2, &h, &m) == 1);

    assert(h.tamanho == 8);
    NoFatia *no = h.inicio;
    verificar_fatia(no, 1, 0, 2);   no = no->prox;
    verificar_fatia(no, 2, 2, 4);   no = no->prox;
    verificar_fatia(no, 3, 4, 5);   no = no->prox;
    verificar_fatia(no, 1, 5, 7);   no = no->prox;
    verificar_fatia(no, 4, 7, 9);   no = no->prox;
    verificar_fatia(no, 2, 9, 10);  no = no->prox;
    verificar_fatia(no, 1, 10, 11); no = no->prox;
    verificar_fatia(no, 4, 11, 13); no = no->prox;
    assert(no == NULL);

    assert(p[0].id == 1 && p[0].tempoTermino == 11 && p[0].tempoRetorno == 11 && p[0].tempoEspera == 6 && p[0].tempoResposta == 0);
    assert(p[1].id == 2 && p[1].tempoTermino == 10 && p[1].tempoRetorno == 9  && p[1].tempoEspera == 6 && p[1].tempoResposta == 1);
    assert(p[2].id == 3 && p[2].tempoTermino == 5  && p[2].tempoRetorno == 3  && p[2].tempoEspera == 2 && p[2].tempoResposta == 2);
    assert(p[3].id == 4 && p[3].tempoTermino == 13 && p[3].tempoRetorno == 9  && p[3].tempoEspera == 5 && p[3].tempoResposta == 3);

    assert(m.tempoTotal == 13);
    assert(m.totalProcessos == 4);
    assert(quase_igual(m.mediaEspera, 4.75));
    assert(quase_igual(m.mediaRetorno, 8.00));
    assert(quase_igual(m.mediaResposta, 1.50));
    assert(quase_igual(m.vazao, 4.0 / 13.0));

    limpar_historico(&h);
    printf("[OK] test_round_robin_exemplo_padrao\n");
}

static void test_round_robin_chegadas_iguais_desempate_id(void) {
    Processo p[3];
    p[0] = criar_processo(3, 0, 4, 0);
    p[1] = criar_processo(1, 0, 4, 0);
    p[2] = criar_processo(2, 0, 4, 0);

    Historico h;
    MetricasGerais m;
    assert(executar_round_robin(p, 3, 2, &h, &m) == 1);

    assert(h.tamanho == 6);
    NoFatia *no = h.inicio;
    verificar_fatia(no, 1, 0, 2);   no = no->prox;
    verificar_fatia(no, 2, 2, 4);   no = no->prox;
    verificar_fatia(no, 3, 4, 6);   no = no->prox;
    verificar_fatia(no, 1, 6, 8);   no = no->prox;
    verificar_fatia(no, 2, 8, 10);  no = no->prox;
    verificar_fatia(no, 3, 10, 12); no = no->prox;
    assert(no == NULL);

    assert(p[0].id == 1 && p[0].tempoTermino == 8  && p[0].tempoEspera == 4 && p[0].tempoResposta == 0);
    assert(p[1].id == 2 && p[1].tempoTermino == 10 && p[1].tempoEspera == 6 && p[1].tempoResposta == 2);
    assert(p[2].id == 3 && p[2].tempoTermino == 12 && p[2].tempoEspera == 8 && p[2].tempoResposta == 4);

    assert(quase_igual(m.mediaEspera, 6.0));
    assert(quase_igual(m.mediaRetorno, 10.0));
    assert(quase_igual(m.mediaResposta, 2.0));
    assert(quase_igual(m.vazao, 0.25));

    limpar_historico(&h);
    printf("[OK] test_round_robin_chegadas_iguais_desempate_id\n");
}

static void test_round_robin_cpu_ociosa(void) {
    Processo p[2];
    p[0] = criar_processo(1, 2, 3, 0);
    p[1] = criar_processo(2, 8, 2, 0);

    Historico h;
    MetricasGerais m;
    assert(executar_round_robin(p, 2, 2, &h, &m) == 1);

    assert(h.tamanho == 5);
    NoFatia *no = h.inicio;
    verificar_fatia(no, -1, 0, 2); no = no->prox;
    verificar_fatia(no, 1, 2, 4);  no = no->prox;
    verificar_fatia(no, 1, 4, 5);  no = no->prox;
    verificar_fatia(no, -1, 5, 8); no = no->prox;
    verificar_fatia(no, 2, 8, 10); no = no->prox;
    assert(no == NULL);

    assert(p[0].tempoTermino == 5  && p[0].tempoRetorno == 3 && p[0].tempoEspera == 0 && p[0].tempoResposta == 0);
    assert(p[1].tempoTermino == 10 && p[1].tempoRetorno == 2 && p[1].tempoEspera == 0 && p[1].tempoResposta == 0);
    assert(m.tempoTotal == 10);
    assert(quase_igual(m.vazao, 0.2));

    limpar_historico(&h);
    printf("[OK] test_round_robin_cpu_ociosa\n");
}

static void test_round_robin_quantum_grande_fcfs(void) {
    Processo p[3];
    p[0] = criar_processo(1, 0, 5, 0);
    p[1] = criar_processo(2, 1, 3, 0);
    p[2] = criar_processo(3, 2, 1, 0);

    Historico h;
    MetricasGerais m;
    assert(executar_round_robin(p, 3, 10, &h, &m) == 1);

    assert(h.tamanho == 3);
    NoFatia *no = h.inicio;
    verificar_fatia(no, 1, 0, 5); no = no->prox;
    verificar_fatia(no, 2, 5, 8); no = no->prox;
    verificar_fatia(no, 3, 8, 9); no = no->prox;
    assert(no == NULL);

    assert(p[0].tempoEspera == 0 && p[0].tempoResposta == 0);
    assert(p[1].tempoEspera == 4 && p[1].tempoResposta == 4);
    assert(p[2].tempoEspera == 6 && p[2].tempoResposta == 6);

    limpar_historico(&h);
    printf("[OK] test_round_robin_quantum_grande_fcfs\n");
}

static void test_round_robin_quantum_1(void) {
    Processo p[2];
    p[0] = criar_processo(1, 0, 3, 0);
    p[1] = criar_processo(2, 0, 2, 0);

    Historico h;
    MetricasGerais m;
    assert(executar_round_robin(p, 2, 1, &h, &m) == 1);

    assert(h.tamanho == 5);
    NoFatia *no = h.inicio;
    verificar_fatia(no, 1, 0, 1); no = no->prox;
    verificar_fatia(no, 2, 1, 2); no = no->prox;
    verificar_fatia(no, 1, 2, 3); no = no->prox;
    verificar_fatia(no, 2, 3, 4); no = no->prox;
    verificar_fatia(no, 1, 4, 5); no = no->prox;
    assert(no == NULL);

    assert(p[0].tempoTermino == 5 && p[0].tempoEspera == 2 && p[0].tempoResposta == 0);
    assert(p[1].tempoTermino == 4 && p[1].tempoEspera == 2 && p[1].tempoResposta == 1);

    limpar_historico(&h);
    printf("[OK] test_round_robin_quantum_1\n");
}

static void test_round_robin_processo_unico(void) {
    Processo p[1];
    p[0] = criar_processo(1, 0, 7, 0);

    Historico h;
    MetricasGerais m;
    assert(executar_round_robin(p, 1, 3, &h, &m) == 1);

    assert(h.tamanho == 3);
    NoFatia *no = h.inicio;
    verificar_fatia(no, 1, 0, 3); no = no->prox;
    verificar_fatia(no, 1, 3, 6); no = no->prox;
    verificar_fatia(no, 1, 6, 7); no = no->prox;
    assert(no == NULL);

    assert(p[0].tempoTermino == 7 && p[0].tempoRetorno == 7 && p[0].tempoEspera == 0 && p[0].tempoResposta == 0);
    assert(m.tempoTotal == 7);

    limpar_historico(&h);
    printf("[OK] test_round_robin_processo_unico\n");
}

static void test_round_robin_entradas_invalidas(void) {
    Processo p[1];
    Historico h;
    MetricasGerais m;

    p[0] = criar_processo(1, 0, 4, 0);
    assert(executar_round_robin(p, 1, 0, &h, &m) == 0);
    assert(executar_round_robin(p, 1, -1, &h, &m) == 0);
    assert(executar_round_robin(p, 0, 2, &h, &m) == 0);
    assert(executar_round_robin(NULL, 1, 2, &h, &m) == 0);

    p[0] = criar_processo(1, 0, 0, 0);
    assert(executar_round_robin(p, 1, 2, &h, &m) == 0);

    p[0] = criar_processo(1, -1, 4, 0);
    assert(executar_round_robin(p, 1, 2, &h, &m) == 0);

    printf("[OK] test_round_robin_entradas_invalidas\n");
}

int main(void) {
    test_fila_circular_encadeada();
    test_historico_encadeado();
    test_ordenacao_chegada_e_desempate_id();
    test_round_robin_exemplo_padrao();
    test_round_robin_chegadas_iguais_desempate_id();
    test_round_robin_cpu_ociosa();
    test_round_robin_quantum_grande_fcfs();
    test_round_robin_quantum_1();
    test_round_robin_processo_unico();
    test_round_robin_entradas_invalidas();

    printf("\nTodos os 10 testes passaram com sucesso. \n");
    return 0;
}
