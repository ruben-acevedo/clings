// 18 - Copiando strings (e o espaço do '\0')
//
// Para copiar uma string é preciso copiar caractere por caractere, ATÉ E
// INCLUINDO o '\0'. O destino precisa ter espaço para tudo isso: uma string
// de 6 letras precisa de um buffer de pelo menos 7 bytes.
// Escrever além do fim do buffer ("buffer overflow") é a origem de muitas
// das falhas de segurança mais famosas da história.
//
// TAREFA: 1) implemente copia;
//         2) conserte o tamanho de buf em main.
// DICA: copia: copie enquanto origem[i] != '\0' e, ao sair do laço, grave o '\0' em destino[i].
// DICA: "clings" tem 6 letras + 1 terminador.
#include <assert.h>
#include <stddef.h>

// Copia origem (incluindo o '\0') para destino.
void copia(char *destino, const char *origem) {
    size_t i = 0;
    while (origem[i] != '\0') {
        destino[i] = origem[i];
        i++;
    }
    destino[i] = '\0';
}

int main(void) {
    char buf[7];
    copia(buf, "clings");
    assert(buf[0] == 'c' && buf[5] == 's');
    assert(buf[6] == '\0');

    char vazio[1];
    copia(vazio, "");
    assert(vazio[0] == '\0');
    return 0;
}
