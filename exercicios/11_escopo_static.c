// EU AINDA NAO TERMINEI
// 11 - Escopo e tempo de vida
//
// Variável LOCAL: nasce quando a função é chamada e morre quando ela
// retorna. A cada chamada começa do zero.
// Variável local "static": é criada uma única vez e MANTÉM o valor entre
// as chamadas.
// Variável GLOBAL (declarada fora das funções): vive o programa inteiro e
// é visível no arquivo todo. Use com moderação: qualquer função pode mexer.
// Uma local com o mesmo nome de uma global "esconde" a global (sombra).
//
// TAREFA: 1) proximo_id deve devolver 1, 2, 3... a cada chamada;
//         2) acumula deve somar v na variável global total.
// DICA: Em proximo_id, declare id como static int.
// DICA: Em acumula, a linha "int total = 0;" cria OUTRA variável que esconde a global. Apague-a.
#include <assert.h>

int total = 0;

int proximo_id(void) {
    int id = 0;
    id++;
    return id;
}

void acumula(int v) {
    int total = 0;
    total += v;
}

int main(void) {
    assert(proximo_id() == 1);
    assert(proximo_id() == 2);
    assert(proximo_id() == 3);

    acumula(5);
    acumula(7);
    assert(total == 12);
    return 0;
}
