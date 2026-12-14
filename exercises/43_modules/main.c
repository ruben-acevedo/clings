// I AM NOT DONE
// 43 - Programs with several files
//
// This exercise is a FOLDER: all of its .c files are compiled together.
// Real programs are split into modules, each with two files:
//   stack.h  the HEADER: the public interface (types and prototypes). It is
//            what the other files see, via #include "stack.h";
//   stack.c  the IMPLEMENTATION: the bodies of the functions.
// Each .c is compiled on its own; then the "linker" puts everything together and connects each
// call to the corresponding function.
//
// Three rules:
//   1) Every header needs an "include guard", so you do not get a
//      redefinition error if it is included twice (directly or
//      indirectly):
//        #ifndef STACK_H
//        #define STACK_H
//        ...contents...
//        #endif
//   2) Whatever the other files use must be declared in the .h.
//   3) A helper function, for internal use in the .c, gets "static": it becomes invisible
//      outside the file (and does not clash with names from other modules).
//
// TASK: 1) stack.h: add the include guard (this file includes
//          stack.h twice: directly and through report.h);
//       2) stack.h: declare stack_pop;
//       3) stack.c: implement stack_pop.
// HINT: The "conflicting types" / "redefinition" errors go away with the guard in stack.h (see how report.h does it).
// HINT: The prototype: int stack_pop(Stack *s, int *value);
// HINT: pop: if s->top == 0 return 0; otherwise *value = s->items[--s->top]; and return 1.
#include <assert.h>

#include "stack.h"
#include "report.h"

int main(void) {
    Stack s;
    stack_init(&s);

    int x = 0;
    assert(!stack_pop(&s, &x)); // empty

    for (int i = 1; i <= STACK_MAX; i++)
        assert(stack_push(&s, i * 10));
    assert(!stack_push(&s, 999)); // full

    assert(report_sum(&s) == 360);

    assert(stack_pop(&s, &x) && x == 80);
    assert(stack_pop(&s, &x) && x == 70);
    assert(report_sum(&s) == 210);
    return 0;
}
