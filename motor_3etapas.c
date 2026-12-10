// Archivo: motor_3etapas.c
// Autor: LuCy (Dominio Publico CC0 - Sin Garantias / Sin Soporte)
// Compilar y validar: gcc -O3 -march=native motor_3etapas.c -o motor && ./motor
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

uint32_t motor_32(uint32_t x) {
    x ^= x >> 17;
    x *= 0xed5ad4bbU;   // Etapa 1
    x ^= x >> 11;
    x *= 0xac4c1b51U;   // Etapa 2
    x ^= x >> 15;
    x *= 0x31848babU;   // Etapa 3
    x ^= x >> 14;
    return x;
}

uint64_t motor_64(uint64_t x) {
    x ^= x >> 34;
    x *= 0xbf58476d1ce4e5b9ULL; // Etapa 1
    x ^= x >> 22;
    x *= 0x94d049bb133111ebULL; // Etapa 2
    x ^= x >> 30;
    x *= 0xd6e8feb86659fd93ULL; // Etapa 3
    x ^= x >> 28;
    return x;
}

void motor_256(uint64_t s[4]) {
    for (int i = 0; i < 4; i++) {
        s[i] ^= (s[i] >> 34) ^ (s[(i + 1) & 3] << 30);
        s[i] *= 0xbf58476d1ce4e5b9ULL; // Etapa 1
    }
    for (int i = 0; i < 4; i++) {
        s[i] ^= (s[i] >> 22) ^ (s[(i + 2) & 3] << 42);
        s[i] *= 0x94d049bb133111ebULL; // Etapa 2
    }
    for (int i = 0; i < 4; i++) {
        s[i] ^= (s[i] >> 30) ^ (s[(i + 3) & 3] << 34);
        s[i] *= 0xd6e8feb86659fd93ULL; // Etapa 3
        s[i] ^= (s[i] >> 28);
    }
}

int main(void) {
    uint32_t x32 = 1;
    for (int i = 0; i < 16; i++) x32 = motor_32(x32);
    assert(x32 == 0xaf4534d9U);

    uint64_t x64 = 1;
    for (int i = 0; i < 16; i++) x64 = motor_64(x64);
    assert(x64 == 0x5613c1b53dec740eULL);

    uint64_t s256[4] = {1, 0, 0, 0};
    for (int i = 0; i < 16; i++) motor_256(s256);
    assert(s256[0] == 0x907b567609c5b415ULL && s256[1] == 0xd0128467693a8b9aULL &&
           s256[2] == 0xaf80c8f1320ed28bULL && s256[3] == 0x0b3ecaffd30e842cULL);

    printf("[OK] ALL DETERMINISTIC TEST VECTORS VERIFIED BIT-FOR-BIT.\n");
    printf("32b  (16 cycles): 0x%08x\n", x32);
    printf("64b  (16 cycles): 0x%016llx\n", (unsigned long long)x64);
    printf("256b (16 cycles): %016llx %016llx %016llx %016llx\n",
           (unsigned long long)s256[0], (unsigned long long)s256[1],
           (unsigned long long)s256[2], (unsigned long long)s256[3]);
    return 0;
}
