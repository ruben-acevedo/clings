// Interface of the stack module: a fixed-size stack of ints.
#ifndef STACK_H
#define STACK_H

#define STACK_MAX 8

typedef struct {
    int items[STACK_MAX];
    int top; // how many items are on the stack
} Stack;

void stack_init(Stack *s);

// Puts value on top. Returns 1, or 0 if the stack is full.
int stack_push(Stack *s, int value);

// Takes the value off the top and stores it in *value. Returns 1, or 0 if the stack is empty.
int stack_pop(Stack *s, int *value);

#endif
