// 16 - Pointer arithmetic
//
// Adding 1 to a pointer advances ONE ELEMENT (not one byte): if p points to
// v[0], p + 1 points to v[1]. In fact v[i] is just another way of
// writing *(v + i).
// Subtracting two pointers into the same array gives the distance in elements.
// A common way to describe a stretch of an array is the pair [begin, end):
// begin points to the first element and end to ONE PAST the last
// (you may point there, but not read from there).
// "const int *p" means: through p you can only read, not modify.
//
// TASK: 1) implement find: returns a pointer to the first
//          occurrence of x in [begin, end), or NULL if there is none;
//       2) implement reverse: reverses the array in place.
// HINT: find: for (const int *p = begin; p != end; p++) if (*p == x) return p;
// HINT: reverse: one pointer at the start, another at the last element (v + n - 1); swap the values and move the two closer while left < right.
#include <assert.h>
#include <stddef.h>

const int *find(const int *begin, const int *end, int x) {
    for (const int *p = begin; p != end; p++)
        if (*p == x)
            return p;
    return NULL;
}

void reverse(int *v, int n) {
    int *left = v, *right = v + n - 1;
    while (left < right) {
        int tmp = *left;
        *left = *right;
        *right = tmp;
        left++;
        right--;
    }
}

int main(void) {
    int v[5] = {10, 20, 30, 40, 50};
    assert(*(v + 2) == 30);

    const int *p = find(v, v + 5, 40);
    assert(p != NULL && *p == 40);
    assert(p - v == 3);
    assert(find(v, v + 5, 99) == NULL);

    reverse(v, 5);
    assert(v[0] == 50 && v[1] == 40 && v[2] == 30 && v[3] == 20 && v[4] == 10);

    int w[4] = {1, 2, 3, 4};
    reverse(w, 4);
    assert(w[0] == 4 && w[1] == 3 && w[2] == 2 && w[3] == 1);
    return 0;
}
