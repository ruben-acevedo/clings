// 21 - Structs
//
// A struct groups several variables ("fields") into a new type:
//   struct point { int x, y; };
//   struct point p = {1, 2};
//   p.x = 10;                  // access with a dot
// Structs are copied by value: assigning, passing to a function or returning
// from a function copies all the fields.
// With a POINTER to a struct, access uses an arrow: ptr->x, which is a
// shorthand for (*ptr).x.
//
// TASK: 1) fix move (the field access is wrong);
//       2) implement add, which returns a new point with the coordinates added.
// HINT: p is a pointer: use p->x and p->y.
// HINT: add: create a struct point r, fill in r.x and r.y and return r;
#include <assert.h>

struct point {
    int x, y;
};

void move(struct point *p, int dx, int dy) {
    p->x += dx;
    p->y += dy;
}

struct point add(struct point a, struct point b) {
    struct point r = {a.x + b.x, a.y + b.y};
    return r;
}

int main(void) {
    struct point p = {1, 1};
    move(&p, 2, 3);
    assert(p.x == 3 && p.y == 4);

    struct point copy = p; // an independent copy
    copy.x = 100;
    assert(p.x == 3);

    struct point s = add(p, copy);
    assert(s.x == 103 && s.y == 8);
    return 0;
}
