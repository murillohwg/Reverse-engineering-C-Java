CC := gcc                       # o compilador (gcc)
CFLAGS_DEBUG := -O0 -g -Wall -Wextra -Wpedantic
                                # flags para compilar (sem otimização, com debug e warnings)
BIN := bin                      # pasta onde os executáveis vão
SRC := src                      # pasta onde estão os .c

all: build                      # regra padrão (roda 'make' chama 'build')

build: $(BIN)/senha_v1 $(BIN)/senha_v2
                                # 'build' depende dos dois binários

$(BIN)/senha_v1: $(SRC)/senha_v1.c
	@mkdir -p $(BIN)            # cria a pasta bin/ se não existir
	$(CC) $(CFLAGS_DEBUG) $< -o $@
                                # gcc -O0 -g -Wall src/senha_v1.c -o bin/senha_v1

$(BIN)/senha_v2: $(SRC)/senha_v2.c
	@mkdir -p $(BIN)
	$(CC) $(CFLAGS_DEBUG) $< -o $@
                                # gcc -O0 -g -Wall src/senha_v2.c -o bin/senha_v2

clean:
	rm -rf $(BIN)/*.o $(BIN)/senha_v1 $(BIN)/senha_v2
                                # apaga os binários (limpeza)

.PHONY: all build clean         # marca como “regras falsas”, não são arquivos
