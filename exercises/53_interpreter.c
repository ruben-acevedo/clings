// I AM NOT DONE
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

typedef struct Interp Interp;

struct Interp {
    int to_define; // replace with the fields you need
};

// Creates an interpreter with no variables. NULL if memory runs out.
Interp *interp_create(void) {
    return NULL;
}

// Frees the interpreter and everything it holds. Accepts NULL.
void interp_destroy(Interp *in) {
    (void)in;
}

// Runs a line: "name = expression" or just "expression".
// Returns 1 and stores the computed value in *result. Returns 0 on
// error (invalid syntax, unknown variable, division by zero); in that
// case no variable is changed.
int interp_run(Interp *in, const char *line, double *result) {
    (void)in;
    (void)line;
    (void)result;
    return 0;
}

// If the variable exists, stores its value in *value and returns 1. Otherwise, 0.
int interp_get(const Interp *in, const char *name, double *value) {
    (void)in;
    (void)name;
    (void)value;
    return 0;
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
