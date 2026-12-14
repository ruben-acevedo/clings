// 06 - char é um número
//
// Um char ocupa 1 byte e guarda o CÓDIGO do caractere (tabela ASCII):
// 'A' é 65, 'B' é 66, ..., 'a' é 97, ..., '0' é 48, '1' é 49...
// Como as letras e os dígitos estão em sequência, dá para fazer conta:
//   'A' + 1 == 'B'        'c' - 'a' == 2        '7' - '0' == 7
//
// TAREFA: implemente as duas funções.
// DICA: maiuscula: se c está entre 'a' e 'z', devolva c - 'a' + 'A'.
// DICA: digito: subtraia '0' do caractere.
#include <assert.h>

// Se c for letra minúscula, devolve a maiúscula. Senão, devolve c sem mudar.
char maiuscula(char c) {
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 'A';
    return c;
}

// Converte o caractere '0'..'9' no número 0..9.
int digito(char c) {
    return c - '0';
}

int main(void) {
    assert('A' + 1 == 'B');
    assert(maiuscula('a') == 'A');
    assert(maiuscula('z') == 'Z');
    assert(maiuscula('Q') == 'Q');
    assert(maiuscula('!') == '!');
    assert(digito('0') == 0);
    assert(digito('7') == 7);
    return 0;
}
