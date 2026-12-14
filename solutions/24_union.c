// 24 - union and "tagged unions"
//
// In a struct, each field has its own space. In a UNION, all the fields
// share the SAME space: only one of them is valid at a time. The size of the union is
// that of its largest field.
// On its own, a union does not know which field is in use. The classic pattern is the
// "tagged union": a struct with an enum (the tag, saying which
// variant it is) plus the union with the data of each variant. This is how
// you represent in C "a value that can be of several types".
//
// The initialization {.kind = CIRCLE, ...} names the fields ("designated
// initializers"). And notice approx(): floating-point numbers accumulate
// rounding errors, so you do not compare doubles with ==.
//
// TASK: implement area:
//   circle: PI * radius * radius;  rectangle: width * height;
//   triangle: base * height / 2.
// HINT: switch (s->kind) and, in each case, read the fields of the right variant: s->u.circle.radius, s->u.rectangle.width...
#include <assert.h>

#define PI 3.14159265358979

typedef enum { CIRCLE, RECTANGLE, TRIANGLE } Kind;

typedef struct {
    Kind kind;
    union {
        struct { double radius; } circle;
        struct { double width, height; } rectangle;
        struct { double base, height; } triangle;
    } u;
} Shape;

double area(const Shape *s) {
    switch (s->kind) {
    case CIRCLE:
        return PI * s->u.circle.radius * s->u.circle.radius;
    case RECTANGLE:
        return s->u.rectangle.width * s->u.rectangle.height;
    case TRIANGLE:
        return s->u.triangle.base * s->u.triangle.height / 2;
    }
    return 0;
}

static int approx(double a, double b) {
    double d = a - b;
    return d < 1e-9 && d > -1e-9;
}

int main(void) {
    Shape c = {.kind = CIRCLE, .u.circle = {2.0}};
    Shape r = {.kind = RECTANGLE, .u.rectangle = {3.0, 4.0}};
    Shape t = {.kind = TRIANGLE, .u.triangle = {6.0, 5.0}};

    assert(sizeof(c.u) == 2 * sizeof(double)); // the size of the largest variant

    assert(approx(area(&c), PI * 4.0));
    assert(approx(area(&r), 12.0));
    assert(approx(area(&t), 15.0));
    return 0;
}
