// 52 - Calculator (recursive parser)
//
// With the tokens in hand, what is missing is understanding the STRUCTURE: in "1 + 2 * 3" the
// multiplication comes first; parentheses change the order. You describe this with
// a GRAMMAR, in which each rule takes care of one precedence level:
//
//   expression = term    { ('+' | '-') term }     <- lowest precedence
//   term       = factor  { ('*' | '/') factor }
//   factor     = NUMBER
//              | '-' factor                       <- negative sign
//              | '(' expression ')'               <- starts over from the top
//
// ({ ... } means "repeated zero or more times".)
// The "recursive descent" technique turns each rule into a function that
// consumes the rule's tokens and returns the computed value. One calls the
// other exactly as the grammar says, and precedence comes for free:
// expression only adds WHOLE terms, so the multiplications have already been
// done inside them.
//
// The Parser keeps the CURRENT token (not yet consumed). Each function looks at
// p->current.kind to decide what to do and calls advance(p) to consume it.
// On error, set p->error = 1 and return 0 (without crashing).
//
// The tokenizer from the previous exercise is already provided below.
//
// TASK: implement expression, term and factor. Division by zero is an error.
// HINT: Start with factor: if it is T_NUM, keep the value, advance and return it. If it is T_MINUS, advance and return -factor(p). If it is T_LPAREN: advance, v = expression(p), require T_RPAREN (otherwise error), advance and return v. Any other token: error.
// HINT: term: v = factor(p); while the current token is T_TIMES or T_DIV: keep the operator, advance, d = factor(p) and combine with v.
// HINT: expression is identical to term, swapping factor for term and the operators for T_PLUS / T_MINUS.
#include <assert.h>
#include <ctype.h>
#include <stdlib.h>

typedef enum { T_NUM, T_PLUS, T_MINUS, T_TIMES, T_DIV, T_LPAREN, T_RPAREN, T_END, T_ERROR } TokenKind;

typedef struct {
    TokenKind kind;
    double value;
} Token;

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

typedef struct {
    const char *cursor; // where the tokenizer is in the text
    Token current;      // the token not yet consumed
    int error;          // becomes 1 if something went wrong
} Parser;

void advance(Parser *p) {
    p->current = next_token(&p->cursor);
}

double expression(Parser *p);
double term(Parser *p);
double factor(Parser *p);

double expression(Parser *p) {
    double v = term(p);
    while (p->current.kind == T_PLUS || p->current.kind == T_MINUS) {
        TokenKind op = p->current.kind;
        advance(p);
        double d = term(p);
        v = op == T_PLUS ? v + d : v - d;
    }
    return v;
}

double term(Parser *p) {
    double v = factor(p);
    while (p->current.kind == T_TIMES || p->current.kind == T_DIV) {
        TokenKind op = p->current.kind;
        advance(p);
        double d = factor(p);
        if (op == T_TIMES)
            v *= d;
        else if (d == 0)
            p->error = 1;
        else
            v /= d;
    }
    return v;
}

double factor(Parser *p) {
    if (p->current.kind == T_NUM) {
        double v = p->current.value;
        advance(p);
        return v;
    }
    if (p->current.kind == T_MINUS) {
        advance(p);
        return -factor(p);
    }
    if (p->current.kind == T_LPAREN) {
        advance(p);
        double v = expression(p);
        if (p->current.kind != T_RPAREN) {
            p->error = 1;
            return 0;
        }
        advance(p);
        return v;
    }
    p->error = 1;
    return 0;
}

// Computes the expression in text. Returns 1 and stores the value in *result,
// or returns 0 if the expression is invalid.
int calculate(const char *text, double *result) {
    Parser p = {.cursor = text, .error = 0};
    advance(&p);
    double v = expression(&p);
    if (p.error || p.current.kind != T_END) // anything left after the expression?
        return 0;
    *result = v;
    return 1;
}

static int approx(double a, double b) {
    double d = a - b;
    return d < 1e-9 && d > -1e-9;
}

int main(void) {
    double r = 0;
    assert(calculate("42", &r) && approx(r, 42));
    assert(calculate("1 + 2", &r) && approx(r, 3));
    assert(calculate("1 + 2 * 3", &r) && approx(r, 7));
    assert(calculate("(1 + 2) * 3", &r) && approx(r, 9));
    assert(calculate("10 / 4", &r) && approx(r, 2.5));
    assert(calculate("8 - 3 - 2", &r) && approx(r, 3)); // left to right
    assert(calculate("-(2 + 3) * 2", &r) && approx(r, -10));
    assert(calculate("2 * (3 + (4 - 1)) / 3", &r) && approx(r, 4));
    assert(calculate("2 - -3", &r) && approx(r, 5));

    assert(!calculate("", &r));
    assert(!calculate("1 +", &r));
    assert(!calculate("(1 + 2", &r));
    assert(!calculate("1 2", &r));
    assert(!calculate("2 $ 3", &r));
    assert(!calculate("1 / 0", &r));
    assert(!calculate("1 / (2 - 2)", &r));
    return 0;
}
