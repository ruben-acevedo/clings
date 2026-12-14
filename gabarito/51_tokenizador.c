// 51 - Tokenizador
//
// Os três últimos exercícios formam um projeto: uma calculadora que
// entende expressões como "12 + 3.5*(4-1)", e depois uma mini linguagem
// com variáveis. É, em miniatura, o que todo compilador e interpretador faz.
//
// O primeiro passo é o TOKENIZADOR (ou "lexer"): transforma o texto bruto
// numa sequência de TOKENS, as "palavras" da linguagem: números,
// operadores, parênteses. Ele pula os espaços e junta os dígitos de cada
// número. Quem vem depois não precisa mais pensar em caracteres.
//
// A função recebe const char **cursor: o ENDEREÇO do ponteiro que marca até
// onde o texto já foi lido. Ela lê um token a partir de *cursor e AVANÇA
// *cursor para logo depois dele, de modo que a próxima chamada continua de
// onde parou (ponteiro para ponteiro, exercício 32).
//
// Úteis: isspace(c) e isdigit(c), de <ctype.h> (passe (unsigned char)c);
// strtod(p, &fim) converte um número real e deixa fim logo depois dele.
//
// TAREFA: implemente proximo_token conforme o comentário dela.
// DICA: Copie o cursor para uma variável local (const char *p = *cursor), pule os espaços com while (isspace((unsigned char)*p)) p++;
// DICA: Se *p == '\0': token T_FIM, SEM avançar além do '\0' (grave *cursor = p).
// DICA: Se é dígito ou '.': valor = strtod(p, &fim); se fim == p é T_ERRO; senão T_NUM e *cursor = fim.
// DICA: Para o resto, um switch (*p) decide o tipo (default: T_ERRO) e *cursor = p + 1.
#include <assert.h>
#include <ctype.h>
#include <stdlib.h>

typedef enum {
    T_NUM,   // um número; o valor fica no campo valor
    T_MAIS,  // +
    T_MENOS, // -
    T_VEZES, // *
    T_DIV,   // /
    T_ABRE,  // (
    T_FECHA, // )
    T_FIM,   // acabou o texto
    T_ERRO   // caractere que não faz parte da linguagem
} TipoToken;

typedef struct {
    TipoToken tipo;
    double valor; // só para T_NUM
} Token;

// Lê o próximo token a partir de *cursor, pulando espaços, e avança *cursor
// para depois dele. No fim do texto devolve T_FIM (quantas vezes for chamada).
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

int main(void) {
    const char *s = "12 + 3.5*(4-1) / 2";
    TipoToken tipos[] = {T_NUM, T_MAIS, T_NUM, T_VEZES, T_ABRE, T_NUM,
                         T_MENOS, T_NUM, T_FECHA, T_DIV, T_NUM, T_FIM};
    double valores[] = {12, 0, 3.5, 0, 0, 4, 0, 1, 0, 0, 2, 0};
    for (int i = 0; i < 12; i++) {
        Token t = proximo_token(&s);
        assert(t.tipo == tipos[i]);
        if (t.tipo == T_NUM)
            assert(t.valor == valores[i]);
    }
    assert(proximo_token(&s).tipo == T_FIM); // continua no fim

    const char *vazio = "   ";
    assert(proximo_token(&vazio).tipo == T_FIM);

    const char *ruim = "2 $ 3";
    assert(proximo_token(&ruim).tipo == T_NUM);
    assert(proximo_token(&ruim).tipo == T_ERRO);
    assert(proximo_token(&ruim).tipo == T_NUM);
    return 0;
}
