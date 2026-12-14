// Implementation of the stack module.
#include "stack.h"

// Internal helper: "static" hides it from the other files.
static int is_full(const Stack *s) {
    return s->top == STACK_MAX;
}

void stack_init(Stack *s) {
    s->top = 0;
}

int stack_push(Stack *s, int value) {
    if (is_full(s))
        return 0;
    s->items[s->top++] = value;
    return 1;
}

int stack_pop(Stack *s, int *value) {
    if (s->top == 0)
        return 0;
    *value = s->items[--s->top];
    return 1;
}
