// 07 - switch
//
// switch compara um valor inteiro com vários "case". A execução PULA para o
// case que bate e continua descendo pelos seguintes até achar um break.
// Esquecer o break é um bug clássico (o compilador aqui está configurado
// para reclamar). Vários case seguidos podem compartilhar o mesmo código.
// "default" pega tudo o que não bateu com nenhum case.
//
// TAREFA: conserte dias_no_mes (ano não bissexto). Mês inválido devolve 0.
// DICA: Termine cada bloco com break;
// DICA: Liste os meses de 31 dias em case e deixe o default para o caso inválido (dias = 0).
#include <assert.h>

int dias_no_mes(int mes) {
    int dias;
    switch (mes) {
    case 2:
        dias = 28;
        break;
    case 4: case 6: case 9: case 11:
        dias = 30;
        break;
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        dias = 31;
        break;
    default:
        dias = 0;
        break;
    }
    return dias;
}

int main(void) {
    assert(dias_no_mes(2) == 28);
    assert(dias_no_mes(4) == 30);
    assert(dias_no_mes(11) == 30);
    assert(dias_no_mes(1) == 31);
    assert(dias_no_mes(12) == 31);
    assert(dias_no_mes(0) == 0);
    assert(dias_no_mes(13) == 0);
    return 0;
}
