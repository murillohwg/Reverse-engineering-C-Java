#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        puts("Uso: ./senha_v1 <senha>");
        return 1;
    }
    const char *segredo = "m0n0l1th";  
    if (strcmp(argv[1], segredo) == 0) {
        puts("Acesso concedido!");
        return 0;
    } else {
        puts("Acesso NEGADO.");
        return 2;
    }
}
