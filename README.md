# Simulador de Escalonamento de Processos - Round Robin

Trabalho teórico-prático da disciplina de **Estrutura de Dados** (2º período) do Curso Superior de Tecnologia em Sistemas para Internet do **Instituto Federal do Acre (IFAC) - Campus Rio Branco**.

- **Professor:** Jonas Pontes
- **Grupo 2:** Eduardo, Cauã e Vileneive
- **Algoritmo implementado:** Round Robin com quantum configurável pelo usuário

---

## 1. Estrutura do Projeto

O código foi dividido em módulos separados entre cabeçalhos (`include/`) e implementações (`src/`), para que cada arquivo tenha uma responsabilidade definida:

```text
simulador-round-robin/
├── include/
│   ├── processo.h        # Struct Processo, MetricasGerais e funcoes de ordenacao
│   ├── fila.h            # TAD Fila Circular usada como fila de prontos
│   ├── historico.h       # TAD Lista Encadeada para armazenar as fatias de execucao
│   ├── escalonador.h     # Assinatura principal do algoritmo Round Robin
│   └── interface.h       # Entrada de dados e exibicao dos resultados no terminal
├── src/
│   ├── processo.c        # Inicializacao de processos e Insertion Sort
│   ├── fila.c            # Implementacao da Fila Circular dinamica
│   ├── historico.c       # Implementacao da Lista Encadeada do historico/Gantt
│   ├── escalonador.c     # Simulacao do Round Robin e calculo das metricas
│   ├── interface.c       # Leitura validada, tabela de metricas e Gantt em texto
│   └── main.c            # Ponto de entrada e menu principal
├── tests/
│   └── test_round_robin.c  # Testes automatizados das estruturas e do algoritmo
├── docs/
│   └── gantt_exemplo.png   # Diagrama de Gantt do exemplo de execucao
├── Makefile
├── .gitignore
└── README.md
```

### Responsabilidade de cada módulo

- **`processo.h / processo.c`**: define a `struct Processo` com os campos recomendados no enunciado (`id`, `tempoChegada`, `duracao`, `prioridade` e `tempoRestante`) mais os campos das métricas calculadas ao final da simulação (`tempoInicio`, `tempoTermino`, `tempoRetorno`, `tempoEspera` e `tempoResposta`). Também concentra a ordenação por tempo de chegada e a reordenação por `id` para exibição da tabela.
- **`fila.h / fila.c`**: implementa a fila circular dinâmica usada como fila de prontos (ready queue).
- **`historico.h / historico.c`**: implementa uma lista encadeada simples para registrar cada fatia de CPU executada (incluindo intervalos em que a CPU fica ociosa).
- **`escalonador.h / escalonador.c`**: executa o laço de simulação do Round Robin, controla o relógio lógico, aplica os critérios de desempate e calcula as métricas individuais e gerais.
- **`interface.h / interface.c`**: faz a leitura validada pelo teclado, disponibiliza um exemplo pronto de demonstração e imprime a ordem de execução, o diagrama de Gantt em texto, a tabela por processo e as métricas gerais.
- **`main.c`**: apresenta o menu inicial, chama a simulação escolhida pelo usuário e garante a liberação da memória alocada ao final de cada execução.

---

## 2. Como Compilar e Executar

O projeto usa apenas bibliotecas padrão da linguagem C (padrão **C99**), sem dependências externas. É necessário ter o compilador `gcc` instalado.

### Compilando diretamente com `gcc`

No diretório raiz do repositório:

**Windows (PowerShell ou Prompt de Comando com MinGW):**
```powershell
gcc -Wall -Wextra -Werror -std=c99 -Iinclude src/main.c src/processo.c src/fila.c src/historico.c src/escalonador.c src/interface.c -o simulador.exe
.\simulador.exe
```

**Linux / macOS:**
```bash
gcc -Wall -Wextra -Werror -std=c99 -Iinclude src/main.c src/processo.c src/fila.c src/historico.c src/escalonador.c src/interface.c -o simulador
./simulador
```

### Compilando com `Makefile`

```bash
# Linux / macOS
make
./simulador

# Windows (MinGW)
mingw32-make
.\simulador.exe
```

### Executando os testes automatizados

O arquivo `tests/test_round_robin.c` testa a fila circular, a lista encadeada, a ordenação e 7 cenários do Round Robin (incluindo chegadas iguais, CPU ociosa, quantum = 1, quantum grande equivalente a FCFS e entradas inválidas).

```bash
# Linux / macOS
gcc -Wall -Wextra -Werror -std=c99 -Iinclude tests/test_round_robin.c src/processo.c src/fila.c src/historico.c src/escalonador.c -o test_runner
./test_runner

# Windows (PowerShell / MinGW)
gcc -Wall -Wextra -Werror -std=c99 -Iinclude tests/test_round_robin.c src/processo.c src/fila.c src/historico.c src/escalonador.c -o test_runner.exe
.\test_runner.exe
```

---

## 3. Decisões de Projeto

1. **Linguagem C (padrão C99):** escolhida por ser a linguagem adotada na disciplina e compatível diretamente com a definição de `struct Processo` sugerida no enunciado.
2. **Manutenção do campo `prioridade` na struct:** o campo `prioridade` foi mantido na `struct Processo` para seguir exatamente a estrutura recomendada no trabalho. Como o algoritmo Round Robin não utiliza prioridade para escalonar, o programa inicializa esse campo com `0` e não solicita esse dado durante o cadastro manual.
3. **Validação de entrada com `fgets` e `strtol`:** em vez de usar `scanf` diretamente (que pode entrar em loop infinito se o usuário digitar letras), toda leitura numérica passa pela função `ler_inteiro`, que rejeita texto inválido, entradas vazias e números fora do limite mínimo permitido (`tempoChegada >= 0`, `duracao >= 1`, `quantum >= 1`).
4. **Representação explícita de CPU ociosa:** caso o primeiro processo chegue depois do instante `0`, ou exista um intervalo sem processos prontos entre o término de um processo e a chegada do próximo, o relógio avança diretamente para a próxima chegada e o intervalo é registrado no histórico com `idProcesso = -1` (exibido como `OCIOSO` na ordem de execução e no diagrama de Gantt).
5. **Separação entre lógica e interface:** o módulo `escalonador.c` não chama `printf` nem lê do teclado. Isso facilita o reaproveitamento do código e permite testar o algoritmo de forma automatizada.
6. **Gerenciamento de memória:** toda memória alocada dinamicamente (vetor de processos, buffer da fila circular e nós da lista encadeada de histórico) é liberada ao final de cada simulação.

---

## 4. Estruturas de Dados Utilizadas e Justificativa

### 4.1. `struct Processo`
Agrupa todos os dados de entrada de cada processo (`id`, `tempoChegada`, `duracao`, `prioridade`, `tempoRestante`) junto com os resultados calculados durante e após a simulação (`tempoInicio`, `tempoTermino`, `tempoRetorno`, `tempoEspera`, `tempoResposta`). O atributo `tempoRestante` é inicializado com `duracao` e decrementado a cada fatia executada até chegar a zero.

### 4.2. Fila Circular Dinâmica (`FilaCircular`)
Usada como **fila de prontos** do Round Robin.

- **Por que fila circular?** No Round Robin, os processos entram e saem da fila o tempo todo: quem termina o quantum sem concluir precisa voltar imediatamente para o final da fila. Em uma fila linear comum sobre vetor, os elementos avançariam até o fim do vetor ou exigiriam deslocar todos os itens a cada remoção (`O(n)`). Com a fila circular, os índices `inicio` e `fim` dão a volta usando o operador módulo (`(indice + 1) % capacidade`), mantendo tanto `fila_enfileirar` quanto `fila_desenfileirar` em **tempo constante `O(1)`** e reaproveitando o mesmo espaço de memória.
- **Capacidade exata:** como no máximo `n` processos existem na simulação, alocar a fila com capacidade `n` garante que nunca haverá estouro (overflow) nem desperdício de memória. A fila armazena os índices dos processos no vetor ordenado.

### 4.3. Lista Encadeada Simples (`HistoricoExecucao`)
Usada para armazenar a **sequência de execução da CPU** (cada bloco `[inicio, fim]` do diagrama de Gantt).

- **Por que lista encadeada?** Antes de rodar a simulação, não é possível saber quantas fatias de CPU serão geradas, pois esse número depende da combinação entre as durações dos processos e o quantum escolhido (um quantum pequeno gera muitas fatias; um quantum grande gera poucas). A lista encadeada cresce dinamicamente conforme cada fatia ocorre e, por manter um ponteiro `fim` além do ponteiro `inicio`, cada inserção no final também tem custo **`O(1)`**.

### 4.4. Ordenação com Insertion Sort
Antes de iniciar a simulação, os processos são ordenados por `tempoChegada` usando **Insertion Sort** (com desempate por `id`). Ao final da simulação, o mesmo método reordena os processos por `id` para imprimir a tabela final em ordem crescente (`P1, P2, ...`). O Insertion Sort foi escolhido por ser simples, estável (preserva a ordem relativa em empates) e eficiente para conjuntos pequenos ou parcialmente ordenados, como os informados manualmente pelo usuário.

---

## 5. Funcionamento do Algoritmo Round Robin

O Round Robin é um algoritmo de escalonamento **preemptivo** baseado em divisão de tempo. Cada processo pronto recebe a CPU por no máximo uma fatia fixa chamada **quantum (`q`)**:

1. Todos os processos têm `tempoRestante` inicializado com sua `duracao` e são ordenados por ordem de chegada.
2. O relógio lógico inicia em `t = 0`. Se o primeiro processo chegar após `t = 0`, registra-se o intervalo ocioso e o relógio avança para a primeira chegada.
3. Todos os processos com `tempoChegada <= tempoAtual` entram na fila circular de prontos.
4. Enquanto houver processos não concluídos:
   - Se a fila estiver vazia, a CPU fica ociosa até o instante de chegada do próximo processo pendente, registrando esse intervalo no histórico.
   - Retira-se o primeiro processo da fila de prontos.
   - Se for a primeira vez que ele recebe a CPU (`tempoInicio == -1`), grava-se `tempoInicio = tempoAtual`.
   - O processo executa por `fatia = min(tempoRestante, quantum)` unidades de tempo.
   - Atualiza-se `tempoAtual += fatia` e `tempoRestante -= fatia`, registrando a fatia na lista encadeada de histórico.
   - Todos os processos novos que chegaram até o novo `tempoAtual` são inseridos na fila de prontos.
   - Se `tempoRestante == 0`, o processo terminou: calculam-se suas métricas (`tempoTermino`, `tempoRetorno`, `tempoEspera` e `tempoResposta`) e incrementa-se o contador de concluídos.
   - Caso contrário (`tempoRestante > 0`), o processo sofre preempção e volta para o final da fila circular.
5. Ao final, calculam-se as médias de espera, retorno e resposta, além da vazão total.

---

## 6. Critérios de Desempate Adotados

1. **Processos com o mesmo tempo de chegada:** entram na fila de prontos em ordem crescente de `id` (`P1` antes de `P2`, e assim por diante). Isso é garantido pela função de comparação usada na ordenação inicial.
2. **Chegada de novo processo no mesmo instante em que termina o quantum do processo atual:** os processos recém-chegados com `tempoChegada <= tempoAtual` são enfileirados **antes** de o processo preemptado retornar ao final da fila de prontos. Essa é a convenção padrão da literatura de Sistemas Operacionais, pois os novos processos já estavam aptos antes da troca de contexto ao fim do quantum.

---

## 7. Forma de Cálculo das Métricas

### Métricas por processo

| Métrica | Fórmula | Significado |
|---|---|---|
| **Completion Time (CT)** | `tempoTermino` | Instante em que o processo conclui toda a sua duração |
| **Turnaround Time (TAT)** | `CT - tempoChegada` | Tempo total decorrido desde a chegada até o término |
| **Waiting Time (WT)** | `TAT - duracao` | Tempo total aguardando na fila de prontos |
| **Response Time (RT)** | `tempoInicio - tempoChegada` | Tempo entre a chegada e a primeira vez em que recebe a CPU |

### Métricas gerais do algoritmo

- **Tempo médio de espera (Average Waiting Time):** soma do `WT` de todos os processos dividida por `n`.
- **Tempo médio de retorno (Average Turnaround Time):** soma do `TAT` de todos os processos dividida por `n`.
- **Tempo médio de resposta (Average Response Time):** soma do `RT` de todos os processos dividida por `n`.
- **Vazão (Throughput):** quantidade de processos concluídos dividida pelo tempo total da simulação (maior `Completion Time`):

```text
Vazao = n / tempoTotal
```

---

## 8. Exemplo de Execução

### Entrada utilizada (Quantum = 2)

| Processo | Tempo de Chegada | Duração (Burst Time) |
|---|---|---|
| P1 | 0 | 5 |
| P2 | 1 | 3 |
| P3 | 2 | 1 |
| P4 | 4 | 4 |

### Rastreamento passo a passo dos turnos

| Intervalo | Processo | Tempo executado | Restante | Eventos na fila ao final da fatia |
|---|---|---|---|---|
| `[0 - 2]` | P1 | 2 | 3 | P2 (t=1) e P3 (t=2) entram antes de P1 voltar -> Fila: `[P2, P3, P1]` |
| `[2 - 4]` | P2 | 2 | 1 | P4 (t=4) entra antes de P2 voltar -> Fila: `[P3, P1, P4, P2]` |
| `[4 - 5]` | P3 | 1 | 0 | P3 conclui (CT=5) -> Fila: `[P1, P4, P2]` |
| `[5 - 7]` | P1 | 2 | 1 | P1 volta para o fim -> Fila: `[P4, P2, P1]` |
| `[7 - 9]` | P4 | 2 | 2 | P4 volta para o fim -> Fila: `[P2, P1, P4]` |
| `[9 - 10]` | P2 | 1 | 0 | P2 conclui (CT=10) -> Fila: `[P1, P4]` |
| `[10 - 11]` | P1 | 1 | 0 | P1 conclui (CT=11) -> Fila: `[P4]` |
| `[11 - 13]` | P4 | 2 | 0 | P4 conclui (CT=13) -> Fila vazia (fim) |

### Diagrama de Gantt

![Diagrama de Gantt do Exemplo Round Robin com Quantum 2](docs/gantt_exemplo.png)

### Saída real do simulador

```text
Executando exemplo padrao:
P1(chegada=0, duracao=5), P2(chegada=1, duracao=3), P3(chegada=2, duracao=1), P4(chegada=4, duracao=4) | Quantum = 2

Ordem de execucao:
P1 [0-2] -> P2 [2-4] -> P3 [4-5] -> P1 [5-7] -> P4 [7-9] -> P2 [9-10] -> P1 [10-11] -> P4 [11-13]

Diagrama de Gantt:
+--------+--------+--------+--------+--------+--------+--------+--------+
|   P1   |   P2   |   P3   |   P1   |   P4   |   P2   |   P1   |   P4   |
+--------+--------+--------+--------+--------+--------+--------+--------+
0        2        4        5        7        9        10       11       13

Tabela de Metricas por Processo:
+------+---------+---------+--------------+---------------+-------------+---------------+
|  ID  | Chegada | Duracao | Termino (CT) | Retorno (TAT) | Espera (WT) | Resposta (RT) |
+------+---------+---------+--------------+---------------+-------------+---------------+
| P1   |       0 |       5 |           11 |            11 |           6 |             0 |
| P2   |       1 |       3 |           10 |             9 |           6 |             1 |
| P3   |       2 |       1 |            5 |             3 |           2 |             2 |
| P4   |       4 |       4 |           13 |             9 |           5 |             3 |
+------+---------+---------+--------------+---------------+-------------+---------------+

Metricas Gerais (Quantum = 2):
- Tempo medio de espera (Average Waiting Time)  : 4.75
- Tempo medio de retorno (Average Turnaround)   : 8.00
- Tempo medio de resposta (Average Response)    : 1.50
- Vazao (Throughput)                            : 0.3077 processos/u.t. (4 processos em 13 u.t.)
```
