// 51 - Tokenizer
//
// The last three exercises form a project: a calculator that
// understands expressions like "12 + 3.5*(4-1)", and then a mini language
// with variables. It is, in miniature, what every compiler and interpreter does.
//
// The first step is the TOKENIZER (or "lexer"): it turns the raw text
// into a sequence of TOKENS, the "words" of the language: numbers,
// operators, parentheses. It skips the spaces and gathers the digits of each
// number. Whoever comes next no longer needs to think about characters.
//
// The function receives const char **cursor: the ADDRESS of the pointer that marks how far
// the text has been read. It reads a token starting at *cursor and ADVANCES
// *cursor to just after it, so the next call continues from
// where it stopped (pointer to pointer, exercise 32).
//
// Useful: isspace(c) and isdigit(c), from <ctype.h> (pass (unsigned char)c);
// strtod(p, &end) converts a real number and leaves end just after it.
//
// TASK: implement next_token according to its comment.
// HINT: Copy the cursor to a local variable (const char *p = *cursor), skip the spaces with while (isspace((unsigned char)*p)) p++;
// HINT: If *p == '\0': token T_END, WITHOUT advancing past the '\0' (store *cursor = p).
// HINT: If it is a digit or '.': value = strtod(p, &end); if end == p it is T_ERROR; otherwise T_NUM and *cursor = end.
// HINT: For the rest, a switch (*p) decides the kind (default: T_ERROR) and *cursor = p + 1.
#include <assert.h>
#include <ctype.h>
#include <stdlib.h>

typedef enum {
    T_NUM,    // a number; the value goes in the value field
    T_PLUS,   // +
    T_MINUS,  // -
    T_TIMES,  // *
    T_DIV,    // /
    T_LPAREN, // (
    T_RPAREN, // )
    T_END,    // the text is over
    T_ERROR   // a character that is not part of the language
} TokenKind;

typedef struct {
    TokenKind kind;
    double value; // only for T_NUM
} Token;

// Reads the next token starting at *cursor, skipping spaces, and advances *cursor
// past it. At the end of the text returns T_END (however many times it is called).
Token next_token(const char **cursor) {
    const char *p = *cursor;
    while (isspace((unsigned char)*p))
        p++;
    Token t = {T_ERROR, 0};
    if (*p == '\0') {
        t.kind = T_END;
        *cursor = p;
        return t;
    }
    if (isdigit((unsigned char)*p) || *p == '.') {
        char *end;
        t.value = strtod(p, &end);
        if (end == p) {
            *cursor = p + 1;
            return t;
        }
        t.kind = T_NUM;
        *cursor = end;
        return t;
    }
    switch (*p) {
    case '+': t.kind = T_PLUS; break;
    case '-': t.kind = T_MINUS; break;
    case '*': t.kind = T_TIMES; break;
    case '/': t.kind = T_DIV; break;
    case '(': t.kind = T_LPAREN; break;
    case ')': t.kind = T_RPAREN; break;
    default: break;
    }
    *cursor = p + 1;
    return t;
}

int main(void) {
    const char *s = "12 + 3.5*(4-1) / 2";
    TokenKind kinds[] = {T_NUM, T_PLUS, T_NUM, T_TIMES, T_LPAREN, T_NUM,
                         T_MINUS, T_NUM, T_RPAREN, T_DIV, T_NUM, T_END};
    double values[] = {12, 0, 3.5, 0, 0, 4, 0, 1, 0, 0, 2, 0};
    for (int i = 0; i < 12; i++) {
        Token t = next_token(&s);
        assert(t.kind == kinds[i]);
        if (t.kind == T_NUM)
            assert(t.value == values[i]);
    }
    assert(next_token(&s).kind == T_END); // stays at the end

    const char *blank = "   ";
    assert(next_token(&blank).kind == T_END);

    const char *bad = "2 $ 3";
    assert(next_token(&bad).kind == T_NUM);
    assert(next_token(&bad).kind == T_ERROR);
    assert(next_token(&bad).kind == T_NUM);
    return 0;
}
