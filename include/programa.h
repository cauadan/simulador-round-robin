#ifndef PROGRAMA_H
#define PROGRAMA_H

#include "escalonador.h"

// Funcoes do menu e controle principal do simulador
void menu(void);
void executar_e_exibir(Processo *processos, int tam, int quantum);
int processar(int op);

#endif
