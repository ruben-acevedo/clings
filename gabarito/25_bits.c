// 25 - Operações com bits
//
// Operadores que trabalham bit a bit:
//   a & b   E          a | b   OU         a ^ b   OU exclusivo
//   ~a      inverte    a << n  desloca para a esquerda    a >> n  para a direita
// Uso clássico: guardar várias opções sim/não ("flags") num único inteiro,
// um bit para cada. 1 << 0 é 001, 1 << 1 é 010, 1 << 2 é 100.
//   ligar:     flags | bit          desligar:  flags & ~bit
//   alternar:  flags ^ bit          testar:    (flags & bit) != 0
//
// <stdint.h> traz inteiros de tamanho exato (uint8_t, uint32_t, int64_t...)
// e <stdbool.h> traz bool, true e false.
//
// TAREFA: implemente as seis funções.
// DICA: As quatro primeiras são as fórmulas da lição acima.
// DICA: conta_bits: enquanto x != 0, some (x & 1) e faça x >>= 1.
// DICA: potencia_de_2: uma potência de 2 tem exatamente um bit ligado. (x & (x - 1)) apaga o bit ligado mais baixo.
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

enum { LEITURA = 1 << 0, ESCRITA = 1 << 1, EXECUCAO = 1 << 2 };

uint32_t liga(uint32_t flags, uint32_t bit) {
    return flags | bit;
}

uint32_t desliga(uint32_t flags, uint32_t bit) {
    return flags & ~bit;
}

uint32_t alterna(uint32_t flags, uint32_t bit) {
    return flags ^ bit;
}

bool tem(uint32_t flags, uint32_t bit) {
    return (flags & bit) != 0;
}

// Quantos bits de x valem 1.
int conta_bits(uint32_t x) {
    int total = 0;
    while (x != 0) {
        total += x & 1;
        x >>= 1;
    }
    return total;
}

bool potencia_de_2(uint32_t x) {
    return x != 0 && (x & (x - 1)) == 0;
}

int main(void) {
    assert(((0xABCD >> 8) & 0xFF) == 0xAB); // extrai o segundo byte

    uint32_t p = 0;
    p = liga(p, LEITURA);
    p = liga(p, EXECUCAO);
    assert(p == 5);
    assert(tem(p, LEITURA) && !tem(p, ESCRITA) && tem(p, EXECUCAO));

    p = desliga(p, LEITURA);
    assert(p == 4);
    p = desliga(p, LEITURA); // desligar de novo não muda nada
    assert(p == 4);

    p = alterna(p, ESCRITA);
    assert(p == 6);
    p = alterna(p, ESCRITA);
    assert(p == 4);

    assert(conta_bits(0) == 0);
    assert(conta_bits(0xFF) == 8);
    assert(conta_bits(0x80000001u) == 2);

    assert(potencia_de_2(1) && potencia_de_2(64));
    assert(!potencia_de_2(0) && !potencia_de_2(6));
    return 0;
}
