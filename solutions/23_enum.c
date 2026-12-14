// 23 - enum
//
// An enum gives names to a list of integer values:
//   typedef enum { RED, YELLOW, GREEN } Light;   // 0, 1, 2
// The code becomes readable (GREEN instead of 2) and the compiler helps: in a
// switch over an enum, it warns you when you forget to handle a value.
// That is valuable when someone adds a new value years later.
//
// TASK: 1) fix next: RED -> GREEN -> YELLOW -> RED;
//       2) implement name: returns "red", "yellow" or "green".
// HINT: The compile error tells you which enum value has no case.
// HINT: name: a switch with a return "text"; in each case.
#include <assert.h>
#include <string.h>

typedef enum { RED, YELLOW, GREEN } Light;

Light next(Light s) {
    switch (s) {
    case RED:
        return GREEN;
    case GREEN:
        return YELLOW;
    case YELLOW:
        return RED;
    }
    return s;
}

const char *name(Light s) {
    switch (s) {
    case RED:
        return "red";
    case YELLOW:
        return "yellow";
    case GREEN:
        return "green";
    }
    return "?";
}

int main(void) {
    assert(RED == 0 && YELLOW == 1 && GREEN == 2);

    assert(next(RED) == GREEN);
    assert(next(GREEN) == YELLOW);
    assert(next(YELLOW) == RED);

    assert(strcmp(name(RED), "red") == 0);
    assert(strcmp(name(YELLOW), "yellow") == 0);
    assert(strcmp(name(GREEN), "green") == 0);
    return 0;
}
