// I AM NOT DONE
// 15 - Arrays turn into pointers
//
// sizeof(thing) gives the size in bytes. For a real array,
//   sizeof(v) / sizeof(v[0])
// gives the number of elements.
//
// BUT: when you pass an array to a function, what arrives there is just a
// pointer to the first element (the array "decays" to a pointer). The
// parameter "int v[]" is exactly the same as "int *v". Inside the function,
// sizeof(v) is the size of a POINTER (8 bytes), not that of the array.
// That is why functions that take arrays also take the size.
//
// TASK: fix count_evens so that it takes the size as a parameter, and
// compute the size in main (there v is still a real array).
// HINT: int count_evens(const int *v, int n) and, in main, count_evens(v, sizeof(v) / sizeof(v[0])).
#include <assert.h>

int count_evens(int v[]) {
    int n = sizeof(v) / sizeof(v[0]);
    int evens = 0;
    for (int i = 0; i < n; i++)
        if (v[i] % 2 == 0)
            evens++;
    return evens;
}

int main(void) {
    int v[] = {2, 3, 4, 6, 7, 8, 10};
    assert(sizeof(v) / sizeof(v[0]) == 7);
    assert(count_evens(v) == 5);
    return 0;
}
