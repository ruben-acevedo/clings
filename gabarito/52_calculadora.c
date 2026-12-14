// 52 - Calculadora (parser recursivo)
//
// Com os tokens em mãos, falta entender a ESTRUTURA: em "1 + 2 * 3" a
// multiplicação vem antes; parênteses mudam a ordem. Descreve-se isso com
// uma GRAMÁTICA, em que cada regra cuida de um nível de precedência:
//
//   expressao = termo  { ('+' | '-') termo }      <- menor precedência
//   termo     = fator  { ('*' | '/') fator }
//   fator     = NUMERO
//             | '-' fator                         <- sinal negativo
//             | '(' expressao ')'                 <- recomeça do topo
//
// ({ ... } significa "repetido zero ou mais vezes".)
// A técnica "descendente recursiva" transforma cada regra numa função que
// consome os tokens da regra e devolve o valor calculado. Uma chama a
// outra exatamente como a gramática manda, e a precedência sai de graça:
// expressao só soma termos INTEIROS, então as multiplicações já foram
// feitas lá dentro.
//
// O Parser guarda o token ATUAL (ainda não consumido). Cada função olha
// p->atual.tipo para decidir o que fazer e chama avanca(p) para consumi-lo.
// Em caso de erro, marque p->erro = 1 e devolva 0 (sem travar).
//
// O tokenizador do exercício anterior já vem pronto abaixo.
//
// TAREFA: implemente expressao, termo e fator. Divisão por zero é erro.
// DICA: Comece por fator: se é T_NUM, guarde o valor, avance e devolva. Se é T_MENOS, avance e devolva -fator(p). Se é T_ABRE: avance, v = expressao(p), exija T_FECHA (senão erro), avance e devolva v. Qualquer outro token: erro.
// DICA: termo: v = fator(p); enquanto o token atual for T_VEZES ou T_DIV: guarde o operador, avance, d = fator(p) e combine com v.
// DICA: expressao é idêntica a termo, trocando fator por termo e os operadores por T_MAIS / T_MENOS.
#include <assert.h>
#include <ctype.h>
#include <stdlib.h>

typedef enum { T_NUM, T_MAIS, T_MENOS, T_VEZES, T_DIV, T_ABRE, T_FECHA, T_FIM, T_ERRO } TipoToken;

typedef struct {
    TipoToken tipo;
    double valor;
} Token;

Token proximo_token(const char **cursor) {
    const char *p = *cursor;
    while (isspace((unsigned char)*p))
        p++;
    Token t = {T_ERRO, 0};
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
    switch (*p) {
    case '+': t.tipo = T_MAIS; break;
    case '-': t.tipo = T_MENOS; break;
    case '*': t.tipo = T_VEZES; break;
    case '/': t.tipo = T_DIV; break;
    case '(': t.tipo = T_ABRE; break;
    case ')': t.tipo = T_FECHA; break;
    default: break;
    }
    *cursor = p + 1;
    return t;
}

typedef struct {
    const char *cursor; // onde o tokenizador está no texto
    Token atual;        // o token ainda não consumido
    int erro;           // vira 1 se algo deu errado
} Parser;

void avanca(Parser *p) {
    p->atual = proximo_token(&p->cursor);
}

double expressao(Parser *p);
double termo(Parser *p);
double fator(Parser *p);

double expressao(Parser *p) {
    double v = termo(p);
    while (p->atual.tipo == T_MAIS || p->atual.tipo == T_MENOS) {
        TipoToken op = p->atual.tipo;
        avanca(p);
        double d = termo(p);
        v = op == T_MAIS ? v + d : v - d;
    }
    return v;
}

double termo(Parser *p) {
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

double fator(Parser *p) {
    if (p->atual.tipo == T_NUM) {
        double v = p->atual.valor;
        avanca(p);
        return v;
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

// Calcula a expressão em texto. Devolve 1 e grava o valor em *resultado,
// ou devolve 0 se a expressão é inválida.
int calcula(const char *texto, double *resultado) {
    Parser p = {.cursor = texto, .erro = 0};
    avanca(&p);
    double v = expressao(&p);
    if (p.erro || p.atual.tipo != T_FIM) // sobrou coisa depois da expressão?
        return 0;
    *resultado = v;
    return 1;
}

static int perto(double a, double b) {
    double d = a - b;
    return d < 1e-9 && d > -1e-9;
}

int main(void) {
    double r = 0;
    assert(calcula("42", &r) && perto(r, 42));
    assert(calcula("1 + 2", &r) && perto(r, 3));
    assert(calcula("1 + 2 * 3", &r) && perto(r, 7));
    assert(calcula("(1 + 2) * 3", &r) && perto(r, 9));
    assert(calcula("10 / 4", &r) && perto(r, 2.5));
    assert(calcula("8 - 3 - 2", &r) && perto(r, 3)); // da esquerda para a direita
    assert(calcula("-(2 + 3) * 2", &r) && perto(r, -10));
    assert(calcula("2 * (3 + (4 - 1)) / 3", &r) && perto(r, 4));
    assert(calcula("2 - -3", &r) && perto(r, 5));

    assert(!calcula("", &r));
    assert(!calcula("1 +", &r));
    assert(!calcula("(1 + 2", &r));
    assert(!calcula("1 2", &r));
    assert(!calcula("2 $ 3", &r));
    assert(!calcula("1 / 0", &r));
    assert(!calcula("1 / (2 - 2)", &r));
    return 0;
}
