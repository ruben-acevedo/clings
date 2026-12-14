// 41 - Arquivos de texto
//
// Arquivos são acessados por um FILE *:
//   FILE *f = fopen("notas.txt", "r");   // "r" lê, "w" cria/sobrescreve, "a" acrescenta
//   if (f == NULL) { ...não abriu: SEMPRE confira... }
//   ...
//   fclose(f);                           // sempre feche
// Para escrever: fprintf(f, formato, ...), igual ao printf.
// Para ler:
//   fgets(linha, sizeof linha, f)   lê uma linha (com o '\n'); devolve NULL no fim;
//   fgetc(f)                        lê um caractere; devolve EOF no fim;
//   fscanf(f, "%d", &x)             lê no formato; devolve quantos itens leu.
// O teclado e a tela também são FILE *: stdin, stdout e stderr. Ler uma
// linha digitada pelo usuário é fgets(linha, sizeof linha, stdin).
//
// Aqui usamos tmpfile(), que cria um arquivo temporário já aberto para
// leitura e escrita, e rewind(f), que volta ao começo do arquivo.
//
// TAREFA: 1) grava: escreve cada nota numa linha;
//         2) conta_linhas: quantos '\n' há no arquivo;
//         3) le_soma: lê todos os inteiros, devolve a soma e grava em *qtd quantos leu.
// DICA: grava: fprintf(f, "%d\n", notas[i]) num for.
// DICA: conta_linhas: int c; while ((c = fgetc(f)) != EOF) if (c == '\n') linhas++;  (c é int, não char, para caber o EOF)
// DICA: le_soma: int x; while (fscanf(f, "%d", &x) == 1) { soma += x; (*qtd)++; }
#include <assert.h>
#include <stdio.h>

void grava(FILE *f, const int *notas, int n) {
    for (int i = 0; i < n; i++)
        fprintf(f, "%d\n", notas[i]);
}

int conta_linhas(FILE *f) {
    int linhas = 0;
    int c;
    while ((c = fgetc(f)) != EOF)
        if (c == '\n')
            linhas++;
    return linhas;
}

int le_soma(FILE *f, int *qtd) {
    int soma = 0, x;
    *qtd = 0;
    while (fscanf(f, "%d", &x) == 1) {
        soma += x;
        (*qtd)++;
    }
    return soma;
}

int main(void) {
    FILE *f = tmpfile();
    assert(f != NULL);

    int notas[] = {7, 10, 4, 9};
    grava(f, notas, 4);

    rewind(f);
    assert(conta_linhas(f) == 4);

    rewind(f);
    int qtd = -1;
    assert(le_soma(f, &qtd) == 30);
    assert(qtd == 4);

    fclose(f);
    return 0;
}
