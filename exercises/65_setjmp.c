// I AM NOT DONE
// 65 - Non-local jumps: setjmp and longjmp
//
// Deep inside a recursive parser, an error has to travel all the way back up:
// every function checks a flag and returns (that is what exercise 52 did).
// <setjmp.h> offers a shortcut, the closest thing C has to exceptions:
//   jmp_buf env;
//   if (setjmp(env) == 0) { ...normal path... }  // setjmp returns 0 the first time
//   else                  { ...error path...  }
//   ...and anywhere deeper:  longjmp(env, 1);    // jumps BACK into setjmp, which now returns 1
// longjmp abandons every function call in between at once.
//
// The price, and why it is used sparingly:
//   - nothing in the abandoned functions gets cleaned up: memory they
//     allocated leaks unless something else keeps track of it;
//   - a local variable of the function that called setjmp, if it changes
//     after setjmp, has an UNDETERMINED value after the jump, unless it is
//     declared volatile. gcc does not always warn. We tried it: without
//     volatile a counter came back right at -O0 and silently as 0 at -O2.
//     The tests here compile without optimization, so they cannot catch it:
//     write the volatile anyway;
//   - never longjmp into a function that has already returned.
//
// The parser below reads nested lists of digits, such as "[1,[2,3],4]", and
// sums them. Any error calls fail(), which must jump back to parse_all.
//
// TASK: 1) implement fail (one line);
//       2) in parse_all, set the jump point with setjmp: when an error jumps
//          back, store the total so far in *sum and return the count so far;
//       3) declare the locals that change after setjmp as volatile.
// HINT: fail: longjmp(ps->on_error, 1);
// HINT: parse_all: right after declaring the locals, if (setjmp(ps.on_error) != 0) { *sum = total; return count; }
// HINT: count and total change after setjmp and are read after the jump: volatile int count = 0; volatile long total = 0;
#include <assert.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const char *p;    // the next character to read
    jmp_buf on_error; // where fail() jumps to
} Parser;

static _Noreturn void fail(Parser *ps) {
    (void)ps;
    fputs("fail() was called, but it does not jump back yet: aborting\n", stderr);
    abort(); // replace these lines with the jump back to parse_all
}

static void expect(Parser *ps, char c) {
    if (*ps->p != c)
        fail(ps);
    ps->p++;
}

static long item(Parser *ps);

// list = '[' [ item { ',' item } ] ']'
static long list(Parser *ps) {
    long total = 0;
    expect(ps, '[');
    if (*ps->p != ']') {
        total += item(ps);
        while (*ps->p == ',') {
            ps->p++;
            total += item(ps);
        }
    }
    expect(ps, ']');
    return total;
}

// item = digit | list
static long item(Parser *ps) {
    if (*ps->p >= '0' && *ps->p <= '9')
        return *ps->p++ - '0';
    return list(ps);
}

// Parses lists separated by spaces, e.g. "[1] [2,[3]]". Returns how many
// lists were complete before the first error (or the end of the text), and
// stores the sum of those lists in *sum.
int parse_all(const char *text, long *sum) {
    Parser ps = {.p = text};
    int count = 0;
    long total = 0;
    while (*ps.p != '\0') {
        total += list(&ps);
        count++;
        while (*ps.p == ' ')
            ps.p++;
    }
    *sum = total;
    return count;
}

int main(void) {
    long sum = -1;
    assert(parse_all("[1,2,3]", &sum) == 1 && sum == 6);
    assert(parse_all("[1,[2,[3,[4]]]] [] [5]", &sum) == 3 && sum == 15);
    assert(parse_all("", &sum) == 0 && sum == 0);

    // errors: the jump comes straight back from deep inside the recursion
    assert(parse_all("[1] [2,3] [4,", &sum) == 2 && sum == 6);
    assert(parse_all("[1,2] x [3]", &sum) == 1 && sum == 3);
    assert(parse_all("[[[[[[[[[[9]]]]]]]]]] [1,]", &sum) == 1 && sum == 9);
    assert(parse_all("]", &sum) == 0 && sum == 0);
    return 0;
}
