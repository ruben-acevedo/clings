// 42 - Arquivos binários
//
// Em vez de texto, dá para gravar os bytes da memória diretamente:
//   fwrite(ponteiro, tamanho_de_cada, quantos, f)   devolve quantos itens gravou
//   fread(ponteiro, tamanho_de_cada, quantos, f)    devolve quantos itens leu
// É rápido e compacto, e como todo registro tem o mesmo tamanho dá para
// pular direto para o i-ésimo:
//   fseek(f, i * sizeof(Conta), SEEK_SET);   // posição a partir do começo
// (SEEK_CUR = a partir da posição atual; SEEK_END = a partir do fim.)
// É a ideia por trás de todo banco de dados.
//
// Cuidado na vida real: esse formato depende da máquina e do compilador
// (ordem dos bytes, espaços de alinhamento dentro da struct). Para trocar
// dados entre máquinas diferentes, define-se um formato explícito.
//
// TAREFA: 1) salva: grava n contas; devolve quantas gravou;
//         2) carrega: lê até max contas; devolve quantas leu;
//         3) atualiza_saldo: muda o saldo da conta de índice i direto no
//            arquivo, sem reescrever as outras. Devolve 0, ou -1 se falhar.
// DICA: salva: return (int)fwrite(cs, sizeof *cs, n, f);   carrega é igual, com fread.
// DICA: atualiza: fseek até a conta i, fread de UMA conta, mude o saldo, fseek de novo para o mesmo lugar (a leitura avançou a posição!) e fwrite. Confira o retorno de cada passo.
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    double saldo;
    char nome[20];
} Conta;

int salva(FILE *f, const Conta *cs, int n) {
    return (int)fwrite(cs, sizeof *cs, n, f);
}

int carrega(FILE *f, Conta *cs, int max) {
    return (int)fread(cs, sizeof *cs, max, f);
}

int atualiza_saldo(FILE *f, int i, double novo_saldo) {
    long pos = (long)i * (long)sizeof(Conta);
    Conta c;
    if (fseek(f, pos, SEEK_SET) != 0 || fread(&c, sizeof c, 1, f) != 1)
        return -1;
    c.saldo = novo_saldo;
    if (fseek(f, pos, SEEK_SET) != 0 || fwrite(&c, sizeof c, 1, f) != 1)
        return -1;
    return 0;
}

int main(void) {
    Conta contas[3] = {{1, 100.0, "Ana"}, {2, 250.5, "Bruno"}, {3, 0.0, "Carla"}};

    FILE *f = tmpfile();
    assert(f != NULL);
    assert(salva(f, contas, 3) == 3);

    assert(atualiza_saldo(f, 1, 999.0) == 0);
    assert(atualiza_saldo(f, 7, 1.0) == -1); // não existe a conta 7

    rewind(f);
    Conta lidas[8];
    assert(carrega(f, lidas, 8) == 3);
    assert(lidas[0].id == 1 && lidas[0].saldo == 100.0);
    assert(lidas[1].id == 2 && lidas[1].saldo == 999.0);
    assert(strcmp(lidas[1].nome, "Bruno") == 0);
    assert(lidas[2].id == 3 && strcmp(lidas[2].nome, "Carla") == 0);

    fclose(f);
    return 0;
}
