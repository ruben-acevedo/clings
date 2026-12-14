// 36 - O pré-processador e as macros
//
// Antes de compilar, o pré-processador trata as linhas com #:
//   #include  cola outro arquivo aqui;
//   #define   cria uma macro: uma substituição de TEXTO, feita às cegas;
//   #ifdef / #ifndef / #if ... #endif   incluem ou excluem trechos do código.
//
// Como a macro com parâmetros é troca de texto, e não uma função:
//   #define DOBRO(x) x + x
//   DOBRO(3) * 2   vira   3 + 3 * 2   que dá 9, não 12!
// Regra de sobrevivência: parênteses em volta de CADA parâmetro e em volta
// da macro INTEIRA:   #define DOBRO(x) ((x) + (x))
// Outro perigo: o argumento é copiado para cada uso, então DOBRO(i++)
// incrementa i duas vezes. Se uma função resolve, prefira a função.
//
// TAREFA: 1) conserte QUADRADO e MAX;
//         2) crie a macro TAM(v): número de elementos de um array (ela só
//            pode ser macro: numa função, o array já teria virado ponteiro).
// DICA: #define QUADRADO(x) ((x) * (x))
// DICA: #define TAM(v) (sizeof(v) / sizeof((v)[0]))
#include <assert.h>

#define QUADRADO(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define TAM(v) (sizeof(v) / sizeof((v)[0]))

#define DEPURANDO
#ifdef DEPURANDO
#define NIVEL 2 // este trecho existe porque DEPURANDO está definida
#else
#define NIVEL 0
#endif

int main(void) {
    assert(NIVEL == 2);

    assert(QUADRADO(3) == 9);
    assert(QUADRADO(1 + 2) == 9);
    assert(100 / QUADRADO(5) == 4);

    assert(MAX(1, 2) == 2);
    assert(MAX(1, 2) * 10 == 20);
    assert(MAX(7, 2) + 1 == 8);

    int v[] = {1, 2, 3, 4, 5, 6, 7};
    assert(TAM(v) == 7);
    return 0;
}
