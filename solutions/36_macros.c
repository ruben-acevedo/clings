// 36 - The preprocessor and macros
//
// Before compiling, the preprocessor handles the lines starting with #:
//   #include  pastes another file here;
//   #define   creates a macro: a TEXT substitution, done blindly;
//   #ifdef / #ifndef / #if ... #endif   include or exclude pieces of code.
//
// Since a macro with parameters is text replacement, and not a function:
//   #define TWICE(x) x + x
//   TWICE(3) * 2   becomes   3 + 3 * 2   which gives 9, not 12!
// Survival rule: parentheses around EACH parameter and around
// the WHOLE macro:   #define TWICE(x) ((x) + (x))
// Another danger: the argument is copied into every use, so TWICE(i++)
// increments i twice. If a function does the job, prefer the function.
//
// TASK: 1) fix SQUARE and MAX;
//       2) create the macro LEN(v): number of elements of an array (it can
//          only be a macro: in a function, the array would already have become a pointer).
// HINT: #define SQUARE(x) ((x) * (x))
// HINT: #define LEN(v) (sizeof(v) / sizeof((v)[0]))
#include <assert.h>

#define SQUARE(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define LEN(v) (sizeof(v) / sizeof((v)[0]))

#define DEBUGGING
#ifdef DEBUGGING
#define LEVEL 2 // this piece exists because DEBUGGING is defined
#else
#define LEVEL 0
#endif

int main(void) {
    assert(LEVEL == 2);

    assert(SQUARE(3) == 9);
    assert(SQUARE(1 + 2) == 9);
    assert(100 / SQUARE(5) == 4);

    assert(MAX(1, 2) == 2);
    assert(MAX(1, 2) * 10 == 20);
    assert(MAX(7, 2) + 1 == 8);

    int v[] = {1, 2, 3, 4, 5, 6, 7};
    assert(LEN(v) == 7);
    return 0;
}
