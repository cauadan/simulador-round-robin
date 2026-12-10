CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -Iinclude

CORE_SRCS = src/processo.c src/fila.c src/historico.c src/escalonador.c
APP_SRCS = src/programa.c src/interface.c $(CORE_SRCS)
TEST_SRCS = tests/test_round_robin.c $(CORE_SRCS)

ifeq ($(OS),Windows_NT)
	APP_BIN = simulador.exe
	TEST_BIN = test_runner.exe
	RM = del /Q /F
else
	APP_BIN = simulador
	TEST_BIN = test_runner
	RM = rm -f
endif

.PHONY: all run test clean

all: $(APP_BIN)

$(APP_BIN): $(APP_SRCS)
	$(CC) $(CFLAGS) $(APP_SRCS) -o $(APP_BIN)

run: $(APP_BIN)
	./$(APP_BIN)

test: $(TEST_SRCS)
	$(CC) $(CFLAGS) $(TEST_SRCS) -o $(TEST_BIN)
	./$(TEST_BIN)

clean:
	-$(RM) $(APP_BIN) $(TEST_BIN)
