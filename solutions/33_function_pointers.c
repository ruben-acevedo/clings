// 33 - Function pointers
//
// Functions have an address too, and you can store it in a variable:
//   int (*f)(int) = twice;   // f points to a function that takes an int and returns an int
//   f(21);                   // calls twice(21)
// The parentheses in (*f) are mandatory. With typedef it gets more readable:
//   typedef int (*Operation)(int, int);
// This lets you pass BEHAVIOR as a parameter: the same function that
// walks an array works for any operation. It is the basis of callbacks,
// command tables, plugins...
//
// TASK: 1) map: replaces each v[i] with f(v[i]);
//       2) count_if: how many elements make pred return true;
//       3) pick: returns the function for '+', '-' or '*'; NULL for anything else.
// HINT: map: v[i] = f(v[i]);    count_if: if (pred(v[i])) total++;
// HINT: pick: a switch (op) with return add; return subtract; ... The function name, without parentheses, is its address.
#include <assert.h>
#include <stddef.h>

int twice(int x) { return x * 2; }
int is_even(int x) { return x % 2 == 0; }
int add(int a, int b) { return a + b; }
int subtract(int a, int b) { return a - b; }
int multiply(int a, int b) { return a * b; }

typedef int (*Operation)(int, int);

void map(int *v, int n, int (*f)(int)) {
    for (int i = 0; i < n; i++)
        v[i] = f(v[i]);
}

int count_if(const int *v, int n, int (*pred)(int)) {
    int total = 0;
    for (int i = 0; i < n; i++)
        if (pred(v[i]))
            total++;
    return total;
}

Operation pick(char op) {
    switch (op) {
    case '+':
        return add;
    case '-':
        return subtract;
    case '*':
        return multiply;
    default:
        return NULL;
    }
}

int main(void) {
    int v[4] = {1, 2, 3, 4};
    assert(count_if(v, 4, is_even) == 2);
    map(v, 4, twice);
    assert(v[0] == 2 && v[1] == 4 && v[2] == 6 && v[3] == 8);
    assert(count_if(v, 4, is_even) == 4);

    assert(pick('+') != NULL && pick('+')(6, 3) == 9);
    assert(pick('-') != NULL && pick('-')(6, 3) == 3);
    assert(pick('*') != NULL && pick('*')(6, 3) == 18);
    assert(pick('?') == NULL);
    return 0;
}
