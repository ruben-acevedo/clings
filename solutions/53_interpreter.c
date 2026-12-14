// 53 - Final project: an interpreter with variables
//
// Last exercise: turn the calculator into a small language with
// VARIABLES. Each line is an assignment or an expression:
//     x = 3 + 4
//     y = x * 2
//     (x + y) / 2
// This time there is no skeleton: only the interface and the tests. You decide the
// structs and how to split the work into functions, and you can (should!) reuse your code
// from exercises 51 and 52. This is the real job: putting together tokenizer,
// parser, a symbol table, dynamic memory and error handling
// in a single program.
//
// A possible plan:
//   1) Tokenizer: copy the one from 52 and add two tokens: T_EQUALS ('=')
//      and T_IDENT (a name: starts with a letter or '_', continues with letters,
//      digits or '_'; isalpha and isalnum help). The Token gets a field
//      for the name, for example char name[32] (treat a longer name as an error).
//   2) Variables: the Interp keeps the name/value pairs. A dynamic vector of
//      structs (exercise 29) with linear search does the job; if you want to go further,
//      use the hash table from 47.
//   3) Parser: copy the one from 52. The Parser gets a pointer to the Interp, and
//      factor gets a new case: T_IDENT looks up the variable's value (if it does not
//      exist, error).
//   4) interp_run: find out whether the line is an assignment by reading the two
//      first tokens (is it T_IDENT followed by T_EQUALS?). If it is, compute the
//      expression that comes after and store it in the variable. If not, start over from the
//      beginning of the line and compute everything as an expression.
//   5) Only change a variable if the whole line is valid.
//
// TASK: implement the four functions (and everything they need).
// HINT: For step 4, keep a copy of the cursor before reading the two tokens: if it is not an assignment, just put the cursor back to the copy.
// HINT: In the assignment, copy the name from the first token BEFORE reading the second (the token gets overwritten).
// HINT: "x = x + 1" works naturally if you compute the expression before storing the variable.
// HINT: Run it often: the sanitizers will point out any leak or invalid access.
#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    T_NUM, T_IDENT, T_PLUS, T_MINUS, T_TIMES, T_DIV,
    T_LPAREN, T_RPAREN, T_EQUALS, T_END, T_ERROR
} TokenKind;

enum { IDENT_MAX = 32 };

typedef struct {
    TokenKind kind;
    double value;        // only for T_NUM
    char name[IDENT_MAX]; // only for T_IDENT
} Token;

static Token next_token(const char **cursor) {
    const char *p = *cursor;
    while (isspace((unsigned char)*p))
        p++;
    Token t = {.kind = T_ERROR};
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
    if (isalpha((unsigned char)*p) || *p == '_') {
        size_t n = 0;
        while (isalnum((unsigned char)p[n]) || p[n] == '_')
            n++;
        *cursor = p + n;
        if (n >= IDENT_MAX) // name too long: stays T_ERROR
            return t;
        memcpy(t.name, p, n);
        t.name[n] = '\0';
        t.kind = T_IDENT;
        return t;
    }
    switch (*p) {
    case '+': t.kind = T_PLUS; break;
    case '-': t.kind = T_MINUS; break;
    case '*': t.kind = T_TIMES; break;
    case '/': t.kind = T_DIV; break;
    case '(': t.kind = T_LPAREN; break;
    case ')': t.kind = T_RPAREN; break;
    case '=': t.kind = T_EQUALS; break;
    default: break;
    }
    *cursor = p + 1;
    return t;
}

// ---- variables: dynamic vector of name/value pairs, with linear search ----

typedef struct {
    char name[IDENT_MAX];
    double value;
} Var;

typedef struct Interp Interp;

struct Interp {
    Var *vars;
    size_t len, cap;
};

static Var *lookup(const Interp *in, const char *name) {
    for (size_t i = 0; i < in->len; i++)
        if (strcmp(in->vars[i].name, name) == 0)
            return &in->vars[i];
    return NULL;
}

// Creates or updates the variable. Returns 0 if memory runs out.
static int define(Interp *in, const char *name, double value) {
    Var *v = lookup(in, name);
    if (v == NULL) {
        if (in->len == in->cap) {
            size_t new_cap = in->cap == 0 ? 8 : in->cap * 2;
            Var *p = realloc(in->vars, new_cap * sizeof *p);
            if (p == NULL)
                return 0;
            in->vars = p;
            in->cap = new_cap;
        }
        v = &in->vars[in->len++];
        strcpy(v->name, name); // fits: the tokenizer limits the name to IDENT_MAX - 1
    }
    v->value = value;
    return 1;
}

// ---- parser: the same as exercise 52, plus variables in factor ----

typedef struct {
    const Interp *in;
    const char *cursor;
    Token current;
    int error;
} Parser;

static void advance(Parser *p) {
    p->current = next_token(&p->cursor);
}

static double expression(Parser *p);

static double factor(Parser *p) {
    if (p->current.kind == T_NUM) {
        double v = p->current.value;
        advance(p);
        return v;
    }
    if (p->current.kind == T_IDENT) {
        const Var *var = lookup(p->in, p->current.name);
        if (var == NULL) {
            p->error = 1;
            return 0;
        }
        advance(p);
        return var->value;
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

static double term(Parser *p) {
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

static double expression(Parser *p) {
    double v = term(p);
    while (p->current.kind == T_PLUS || p->current.kind == T_MINUS) {
        TokenKind op = p->current.kind;
        advance(p);
        double d = term(p);
        v = op == T_PLUS ? v + d : v - d;
    }
    return v;
}

// ---- interface ----

// Creates an interpreter with no variables. NULL if memory runs out.
Interp *interp_create(void) {
    return calloc(1, sizeof(Interp)); // vars NULL, len 0, cap 0
}

// Frees the interpreter and everything it holds. Accepts NULL.
void interp_destroy(Interp *in) {
    if (in == NULL)
        return;
    free(in->vars);
    free(in);
}

// Runs a line: "name = expression" or just "expression".
// Returns 1 and stores the computed value in *result. Returns 0 on
// error (invalid syntax, unknown variable, division by zero); in that
// case no variable is changed.
int interp_run(Interp *in, const char *line, double *result) {
    // Is it an assignment? Peek at the first two tokens.
    const char *cursor = line;
    Token first = next_token(&cursor);
    int assignment = first.kind == T_IDENT && next_token(&cursor).kind == T_EQUALS;
    if (!assignment)
        cursor = line; // it was not: start over from the beginning

    Parser p = {.in = in, .cursor = cursor, .error = 0};
    advance(&p);
    double v = expression(&p);
    if (p.error || p.current.kind != T_END)
        return 0;
    if (assignment && !define(in, first.name, v)) // only store when the whole line is valid
        return 0;
    *result = v;
    return 1;
}

// If the variable exists, stores its value in *value and returns 1. Otherwise, 0.
int interp_get(const Interp *in, const char *name, double *value) {
    const Var *v = lookup(in, name);
    if (v == NULL)
        return 0;
    *value = v->value;
    return 1;
}

static int approx(double a, double b) {
    double d = a - b;
    return d < 1e-9 && d > -1e-9;
}

int main(void) {
    Interp *in = interp_create();
    assert(in != NULL);
    double r = 0, v = 0;

    // plain expressions still work
    assert(interp_run(in, "1 + 2 * 3", &r) && approx(r, 7));

    // assignment and use
    assert(interp_run(in, "x = 3 + 4", &r) && approx(r, 7));
    assert(interp_get(in, "x", &v) && approx(v, 7));
    assert(interp_run(in, "y = x * 2", &r) && approx(r, 14));
    assert(interp_run(in, "y - x", &r) && approx(r, 7));
    assert(interp_run(in, "(x + y) / 2", &r) && approx(r, 10.5));
    assert(interp_run(in, "-x", &r) && approx(r, -7));

    // reassignment using the old value
    assert(interp_run(in, "x = x + 1", &r) && approx(r, 8));
    assert(interp_get(in, "x", &v) && approx(v, 8));

    // names with letters, digits and '_'
    assert(interp_run(in, "  rate_2 = 0.5  ", &r) && approx(r, 0.5));
    assert(interp_run(in, "_t = rate_2 * 4", &r) && approx(r, 2));
    assert(interp_run(in, "xy = 100", &r));
    assert(interp_get(in, "x", &v) && approx(v, 8)); // "x" and "xy" are different variables

    // errors
    assert(!interp_get(in, "z", &v));
    assert(!interp_run(in, "z + 1", &r)); // unknown variable
    assert(!interp_run(in, "", &r));
    assert(!interp_run(in, "x =", &r));
    assert(!interp_run(in, "= 5", &r));
    assert(!interp_run(in, "3 = 4", &r));
    assert(!interp_run(in, "x = 1 +", &r));
    assert(!interp_run(in, "x = 2 $ 3", &r));
    assert(!interp_run(in, "x = 1 / 0", &r));
    assert(!interp_run(in, "x y", &r));
    assert(!interp_run(in, "w = w + 1", &r)); // w does not exist yet
    assert(!interp_get(in, "w", &v));
    assert(interp_get(in, "x", &v) && approx(v, 8)); // the errors did not touch x

    // many variables
    char line[64];
    for (int i = 0; i < 300; i++) {
        snprintf(line, sizeof line, "v%d = %d * 2", i, i);
        assert(interp_run(in, line, &r) && approx(r, i * 2));
    }
    assert(interp_run(in, "total = v0 + v150 + v299", &r) && approx(r, 898));
    assert(interp_get(in, "v42", &v) && approx(v, 84));

    interp_destroy(in);
    interp_destroy(NULL);
    return 0;
}
