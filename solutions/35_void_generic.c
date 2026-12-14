// 35 - Generic code with void *
//
// Now it is your turn to write functions that work for any type,
// like qsort. The rules of void *:
//   - any pointer converts to void * and back, without a cast;
//   - you cannot read *p nor do p + 1 on a void *: the compiler does not know
//     the size of the element. You receive the size as a parameter and
//     work in BYTES, converting to unsigned char *;
//   - memcpy(dest, src, n) copies n bytes from one place to another.
// The i-th element of a generic array is at (char *)base + i * size.
//
// TASK: 1) swap: swaps the contents of a and b, which have size bytes each;
//       2) search: returns a pointer to the first element for which
//          cmp(key, element) == 0, or NULL.
// HINT: swap: unsigned char *pa = a, *pb = b; and swap byte by byte in a for from 0 to size.
// HINT: search: unsigned char *p = base; for each i, elem = p + i * size; if (cmp(key, elem) == 0) return elem;
#include <assert.h>
#include <stddef.h>
#include <string.h>

void swap(void *a, void *b, size_t size) {
    unsigned char *pa = a, *pb = b;
    for (size_t i = 0; i < size; i++) {
        unsigned char tmp = pa[i];
        pa[i] = pb[i];
        pb[i] = tmp;
    }
}

void *search(const void *key, void *base, size_t n, size_t size,
             int (*cmp)(const void *, const void *)) {
    unsigned char *p = base;
    for (size_t i = 0; i < n; i++) {
        void *elem = p + i * size;
        if (cmp(key, elem) == 0)
            return elem;
    }
    return NULL;
}

int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int cmp_text(const void *a, const void *b) {
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

typedef struct {
    int x, y;
} Point;

int main(void) {
    int a = 1, b = 2;
    swap(&a, &b, sizeof a);
    assert(a == 2 && b == 1);

    double c = 1.5, d = 2.5;
    swap(&c, &d, sizeof c);
    assert(c == 2.5 && d == 1.5);

    Point p = {1, 2}, q = {3, 4};
    swap(&p, &q, sizeof p);
    assert(p.x == 3 && p.y == 4 && q.x == 1 && q.y == 2);

    int v[] = {7, 3, 9, 3};
    int key = 3;
    assert(search(&key, v, 4, sizeof v[0], cmp_int) == &v[1]);
    key = 8;
    assert(search(&key, v, 4, sizeof v[0], cmp_int) == NULL);

    const char *fruits[] = {"grape", "kiwi", "cashew"};
    const char *wanted = "cashew";
    assert(search(&wanted, fruits, 3, sizeof fruits[0], cmp_text) == &fruits[2]);
    return 0;
}
