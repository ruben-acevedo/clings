// 59 - Modern C (C99 and C11)
//
// Many tutorials stop at 1989's C. Some newer standard features worth knowing:
//   - static_assert(condition, "message") (<assert.h>): checked at COMPILE
//     time. Perfect for assumptions about sizes and layouts: if one stops
//     being true, the build fails instead of the program misbehaving.
//   - compound literals: (Type){...} creates an unnamed value on the spot:
//       draw((Point){1, 2});       int *v = (int[]){3, 1, 2};
//   - flexible array member: the LAST field of a struct may be an array with
//     no size, "char data[];". You allocate the struct plus as many elements
//     as you need in a SINGLE malloc: malloc(sizeof(Str) + n). One block, one
//     free, and the data sits right next to its header.
//   - _Generic(x, int: a, double: b, default: c) picks an expression based on
//     the TYPE of x, at compile time. It lets one macro work for several
//     types, like the type-generic math functions of <tgmath.h>.
//
// TASK: 1) the static_assert below is false and stops the build: find out
//          the real size of Rgb and fix it;
//       2) implement str_new with a single malloc;
//       3) complete TYPE_NAME so that it also recognizes double and char *.
// HINT: Rgb has three uint8_t fields, and bytes need no padding between them: sizeof(Rgb) is 3.
// HINT: str_new: Str *p = malloc(sizeof *p + n + 1); then set p->len and memcpy the n + 1 bytes (with the '\0') into p->data.
// HINT: TYPE_NAME: add double: "double", and char *: "char *", to the _Generic list.
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint8_t r, g, b;
} Rgb;

static_assert(sizeof(Rgb) == 3, "an Rgb must take exactly 3 bytes");

typedef struct {
    size_t len;
    char data[]; // flexible array member: len + 1 bytes follow the struct
} Str;

// Creates a Str holding a copy of s, with ONE malloc. The caller frees it with free().
Str *str_new(const char *s) {
    size_t n = strlen(s);
    Str *p = malloc(sizeof *p + n + 1);
    if (p == NULL)
        return NULL;
    p->len = n;
    memcpy(p->data, s, n + 1);
    return p;
}

#define TYPE_NAME(x) _Generic((x), int: "int", double: "double", char *: "char *", default: "other")

typedef struct {
    int x, y;
} Point;

static int manhattan(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main(void) {
    Str *s = str_new("clings");
    assert(s != NULL && s->len == 6 && strcmp(s->data, "clings") == 0);
    free(s); // one malloc, one free

    assert(manhattan((Point){1, 2}, (Point){4, 6}) == 7); // compound literals
    int *v = (int[]){10, 20, 30};
    assert(v[2] == 30);

    char word[] = "hi";
    assert(strcmp(TYPE_NAME(42), "int") == 0);
    assert(strcmp(TYPE_NAME(4.2), "double") == 0);
    assert(strcmp(TYPE_NAME(word), "char *") == 0); // the array decays to char *
    assert(strcmp(TYPE_NAME('c'), "int") == 0);    // surprise: in C, 'c' is an int
    assert(strcmp(TYPE_NAME(4.2f), "other") == 0); // float is not double
    return 0;
}
