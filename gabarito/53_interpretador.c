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

typedef enum {
    T_NUM, T_IDENT, T_MAIS, T_MENOS, T_VEZES, T_DIV,
    T_ABRE, T_FECHA, T_IGUAL, T_FIM, T_ERRO
} TipoToken;

enum { NOME_MAX = 32 };

typedef struct {
    TipoToken tipo;
    double valor;        // só para T_NUM
    char nome[NOME_MAX]; // só para T_IDENT
} Token;

static Token proximo_token(const char **cursor) {
    const char *p = *cursor;
    while (isspace((unsigned char)*p))
        p++;
    Token t = {.tipo = T_ERRO};
    if (*p == '\0') {
        t.tipo = T_FIM;
        *cursor = p;
        return t;
    }
    if (isdigit((unsigned char)*p) || *p == '.') {
        char *fim;
        t.valor = strtod(p, &fim);
        if (fim == p) {
            *cursor = p + 1;
            return t;
        }
        t.tipo = T_NUM;
        *cursor = fim;
        return t;
    }
    if (isalpha((unsigned char)*p) || *p == '_') {
        size_t n = 0;
        while (isalnum((unsigned char)p[n]) || p[n] == '_')
            n++;
        *cursor = p + n;
        if (n >= NOME_MAX) // nome comprido demais: fica T_ERRO
            return t;
        memcpy(t.nome, p, n);
        t.nome[n] = '\0';
        t.tipo = T_IDENT;
        return t;
    }
    switch (*p) {
    case '+': t.tipo = T_MAIS; break;
    case '-': t.tipo = T_MENOS; break;
    case '*': t.tipo = T_VEZES; break;
    case '/': t.tipo = T_DIV; break;
    case '(': t.tipo = T_ABRE; break;
    case ')': t.tipo = T_FECHA; break;
    case '=': t.tipo = T_IGUAL; break;
    default: break;
    }
    *cursor = p + 1;
    return t;
}

// ---- variáveis: vetor dinâmico de pares nome/valor, com busca linear ----

typedef struct {
    char nome[NOME_MAX];
    double valor;
} Var;

typedef struct Interp Interp;

struct Interp {
    Var *vars;
    size_t tam, cap;
};

static Var *procura(const Interp *in, const char *nome) {
    for (size_t i = 0; i < in->tam; i++)
        if (strcmp(in->vars[i].nome, nome) == 0)
            return &in->vars[i];
    return NULL;
}

// Cria ou atualiza a variável. Devolve 0 se faltar memória.
static int define(Interp *in, const char *nome, double valor) {
    Var *v = procura(in, nome);
    if (v == NULL) {
        if (in->tam == in->cap) {
            size_t nova = in->cap == 0 ? 8 : in->cap * 2;
            Var *p = realloc(in->vars, nova * sizeof *p);
            if (p == NULL)
                return 0;
            in->vars = p;
            in->cap = nova;
        }
        v = &in->vars[in->tam++];
        strcpy(v->nome, nome); // cabe: o tokenizador limita o nome a NOME_MAX - 1
    }
    v->valor = valor;
    return 1;
}

// ---- parser: o mesmo do exercício 52, mais variáveis em fator ----

typedef struct {
    const Interp *in;
    const char *cursor;
    Token atual;
    int erro;
} Parser;

static void avanca(Parser *p) {
    p->atual = proximo_token(&p->cursor);
}

static double expressao(Parser *p);

static double fator(Parser *p) {
    if (p->atual.tipo == T_NUM) {
        double v = p->atual.valor;
        avanca(p);
        return v;
    }
    if (p->atual.tipo == T_IDENT) {
        const Var *var = procura(p->in, p->atual.nome);
        if (var == NULL) {
            p->erro = 1;
            return 0;
        }
        avanca(p);
        return var->valor;
    }
    if (p->atual.tipo == T_MENOS) {
        avanca(p);
        return -fator(p);
    }
    if (p->atual.tipo == T_ABRE) {
        avanca(p);
        double v = expressao(p);
        if (p->atual.tipo != T_FECHA) {
            p->erro = 1;
            return 0;
        }
        avanca(p);
        return v;
    }
    p->erro = 1;
    return 0;
}

static double termo(Parser *p) {
    double v = fator(p);
    while (p->atual.tipo == T_VEZES || p->atual.tipo == T_DIV) {
        TipoToken op = p->atual.tipo;
        avanca(p);
        double d = fator(p);
        if (op == T_VEZES)
            v *= d;
        else if (d == 0)
            p->erro = 1;
        else
            v /= d;
    }
    return v;
}

static double expressao(Parser *p) {
    double v = termo(p);
    while (p->atual.tipo == T_MAIS || p->atual.tipo == T_MENOS) {
        TipoToken op = p->atual.tipo;
        avanca(p);
        double d = termo(p);
        v = op == T_MAIS ? v + d : v - d;
    }
    return v;
}

// ---- interface ----

// Cria um interpretador sem nenhuma variável. NULL se faltar memória.
Interp *interp_cria(void) {
    return calloc(1, sizeof(Interp)); // vars NULL, tam 0, cap 0
}

// Libera o interpretador e tudo o que ele guarda. Aceita NULL.
void interp_destroi(Interp *in) {
    if (in == NULL)
        return;
    free(in->vars);
    free(in);
}

// Executa uma linha: "nome = expressão" ou só "expressão".
// Devolve 1 e grava o valor calculado em *resultado. Devolve 0 em caso de
// erro (sintaxe inválida, variável inexistente, divisão por zero); nesse
// caso nenhuma variável é alterada.
int interp_executa(Interp *in, const char *linha, double *resultado) {
    // É atribuição? Espia os dois primeiros tokens.
    const char *cursor = linha;
    Token primeiro = proximo_token(&cursor);
    int atribuicao = primeiro.tipo == T_IDENT && proximo_token(&cursor).tipo == T_IGUAL;
    if (!atribuicao)
        cursor = linha; // não era: recomeça do início

    Parser p = {.in = in, .cursor = cursor, .erro = 0};
    avanca(&p);
    double v = expressao(&p);
    if (p.erro || p.atual.tipo != T_FIM)
        return 0;
    if (atribuicao && !define(in, primeiro.nome, v)) // só grava com a linha toda válida
        return 0;
    *resultado = v;
    return 1;
}

// Se a variável existe, grava o valor em *valor e devolve 1. Senão, 0.
int interp_pega(const Interp *in, const char *nome, double *valor) {
    const Var *v = procura(in, nome);
    if (v == NULL)
        return 0;
    *valor = v->valor;
    return 1;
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
