#include <stdio.h>
#include <stdint.h>
#include <string.h>

static uint32_t mix(uint32_t x) {
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return x;
}

static uint32_t hash_str(const char *s) {
    uint32_t h = 0xC0FFEEu; // seed
    for (size_t i = 0; s[i]; i++) {
        h = mix(h ^ (unsigned char)s[i]);
    }
    return h;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        puts("Uso: ./senha_v2 <senha>");
        return 1;
    }
    
    const uint32_t alvo = 0x6F0B04CBu;
    if (hash_str(argv[1]) == alvo) {
        puts("Acesso concedido!");
        return 0;
    }
    puts("Acesso NEGADO.");
    return 2;
}
