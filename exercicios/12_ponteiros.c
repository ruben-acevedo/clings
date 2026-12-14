// EU AINDA NAO TERMINEI
// 12 - Ponteiros
//
// Toda variável mora em algum endereço da memória. Um PONTEIRO é uma
// variável que guarda um endereço.
//   int x = 10;
//   int *p = &x;   // &x = "endereço de x". p aponta para x.
//   *p = 20;       // *p = "o que está no endereço guardado em p". Agora x vale 20.
// O * aparece em dois papéis: na declaração (int *p) diz "p é ponteiro
// para int"; numa expressão (*p) acessa o valor apontado.
// Um ponteiro que não aponta para nada deve valer NULL. Acessar *p com p
// nulo ou inválido derruba o programa.
//
// TAREFA: 1) conserte a inicialização de p;
//         2) faça q apontar para y e, usando só q, some 41 a y.
// DICA: p precisa guardar o ENDEREÇO de x, não o valor: use &x.
// DICA: q = &y;  depois  *q = *q + 41;  (ou *q += 41;)
#include <assert.h>

int main(void) {
    int x = 10;
    int *p = x;
    *p = 20;
    assert(x == 20);

    int y = 1;
    int *q = &x;
    // escreva aqui

    assert(q == &y);
    assert(y == 42);
    assert(x == 20);
    return 0;
}
