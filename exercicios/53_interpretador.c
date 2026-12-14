// EU AINDA NAO TERMINEI
// 53 - Projeto final: um interpretador com variáveis
//
// Último exercício: transforme a calculadora numa pequena linguagem com
// VARIÁVEIS. Cada linha é uma atribuição ou uma expressão:
//     x = 3 + 4
//     y = x * 2
//     (x + y) / 2
// Desta vez não há esqueleto: só a interface e os testes. Você decide as
// structs e como dividir em funções, e pode (deve!) reaproveitar seu código
// dos exercícios 51 e 52. É o trabalho de verdade: juntar tokenizador,
// parser, uma tabela de símbolos, memória dinâmica e tratamento de erros
// num programa só.
//
// Um roteiro possível:
//   1) Tokenizador: copie o do 52 e acrescente dois tokens: T_IGUAL ('=')
//      e T_IDENT (um nome: começa com letra ou '_', segue com letras,
//      dígitos ou '_'; isalpha e isalnum ajudam). O Token ganha um campo
//      para o nome, por exemplo char nome[32] (trate nome maior que isso como erro).
//   2) Variáveis: o Interp guarda os pares nome/valor. Um vetor dinâmico de
//      structs (exercício 29) com busca linear resolve; se quiser ir além,
//      use a tabela hash do 47.
//   3) Parser: copie o do 52. O Parser ganha um ponteiro para o Interp, e
//      fator ganha um caso: T_IDENT busca o valor da variável (se ela não
//      existe, erro).
//   4) interp_executa: descubra se a linha é uma atribuição lendo os dois
//      primeiros tokens (é T_IDENT seguido de T_IGUAL?). Se for, calcule a
//      expressão que vem depois e guarde na variável. Se não, recomece do
//      início da linha e calcule tudo como expressão.
//   5) Só altere uma variável se a linha inteira for válida.
//
// TAREFA: implemente as quatro funções (e tudo de que elas precisarem).
// DICA: Para o passo 4, guarde uma cópia do cursor antes de ler os dois tokens: se não for atribuição, basta voltar o cursor para a cópia.
// DICA: Na atribuição, copie o nome do primeiro token ANTES de ler o segundo (o token é sobrescrito).
// DICA: "x = x + 1" funciona naturalmente se você calcular a expressão antes de gravar a variável.
// DICA: Rode sempre: os sanitizers vão apontar qualquer vazamento ou acesso inválido.
#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Interp Interp;

struct Interp {
    int a_definir; // troque pelos campos de que você precisar
};

// Cria um interpretador sem nenhuma variável. NULL se faltar memória.
Interp *interp_cria(void) {
    return NULL;
}

// Libera o interpretador e tudo o que ele guarda. Aceita NULL.
void interp_destroi(Interp *in) {
    (void)in;
}

// Executa uma linha: "nome = expressão" ou só "expressão".
// Devolve 1 e grava o valor calculado em *resultado. Devolve 0 em caso de
// erro (sintaxe inválida, variável inexistente, divisão por zero); nesse
// caso nenhuma variável é alterada.
int interp_executa(Interp *in, const char *linha, double *resultado) {
    (void)in;
    (void)linha;
    (void)resultado;
    return 0;
}

// Se a variável existe, grava o valor em *valor e devolve 1. Senão, 0.
int interp_pega(const Interp *in, const char *nome, double *valor) {
    (void)in;
    (void)nome;
    (void)valor;
    return 0;
}

static int perto(double a, double b) {
    double d = a - b;
    return d < 1e-9 && d > -1e-9;
}

int main(void) {
    Interp *in = interp_cria();
    assert(in != NULL);
    double r = 0, v = 0;

    // expressões simples continuam funcionando
    assert(interp_executa(in, "1 + 2 * 3", &r) && perto(r, 7));

    // atribuição e uso
    assert(interp_executa(in, "x = 3 + 4", &r) && perto(r, 7));
    assert(interp_pega(in, "x", &v) && perto(v, 7));
    assert(interp_executa(in, "y = x * 2", &r) && perto(r, 14));
    assert(interp_executa(in, "y - x", &r) && perto(r, 7));
    assert(interp_executa(in, "(x + y) / 2", &r) && perto(r, 10.5));
    assert(interp_executa(in, "-x", &r) && perto(r, -7));

    // reatribuição usando o valor antigo
    assert(interp_executa(in, "x = x + 1", &r) && perto(r, 8));
    assert(interp_pega(in, "x", &v) && perto(v, 8));

    // nomes com letras, dígitos e '_'
    assert(interp_executa(in, "  taxa_2 = 0.5  ", &r) && perto(r, 0.5));
    assert(interp_executa(in, "_t = taxa_2 * 4", &r) && perto(r, 2));
    assert(interp_executa(in, "xy = 100", &r));
    assert(interp_pega(in, "x", &v) && perto(v, 8)); // "x" e "xy" são variáveis diferentes

    // erros
    assert(!interp_pega(in, "z", &v));
    assert(!interp_executa(in, "z + 1", &r)); // variável inexistente
    assert(!interp_executa(in, "", &r));
    assert(!interp_executa(in, "x =", &r));
    assert(!interp_executa(in, "= 5", &r));
    assert(!interp_executa(in, "3 = 4", &r));
    assert(!interp_executa(in, "x = 1 +", &r));
    assert(!interp_executa(in, "x = 2 $ 3", &r));
    assert(!interp_executa(in, "x = 1 / 0", &r));
    assert(!interp_executa(in, "x y", &r));
    assert(!interp_executa(in, "w = w + 1", &r)); // w ainda não existe
    assert(!interp_pega(in, "w", &v));
    assert(interp_pega(in, "x", &v) && perto(v, 8)); // os erros não mexeram em x

    // muitas variáveis
    char linha[64];
    for (int i = 0; i < 300; i++) {
        snprintf(linha, sizeof linha, "v%d = %d * 2", i, i);
        assert(interp_executa(in, linha, &r) && perto(r, i * 2));
    }
    assert(interp_executa(in, "total = v0 + v150 + v299", &r) && perto(r, 898));
    assert(interp_pega(in, "v42", &v) && perto(v, 84));

    interp_destroi(in);
    interp_destroi(NULL);
    return 0;
}
