// 14 - Arrays
//
// An array is a sequence of elements of the same type, side by side in memory:
//   int v[5] = {1, 2, 3, 4, 5};
// Indexes go from 0 to size-1. C does NOT check the bounds: reading v[5] here
// is reading memory that is not yours. Sometimes it "works", sometimes it blows up. The
// exercises run with AddressSanitizer, which reports this kind of access.
// The array does not know its own size: whoever receives it must receive n as well.
//
// TASK: 1) fix sum (the sanitizer will point out the problem);
//       2) implement largest, which returns the largest element (n >= 1).
// HINT: With n elements, the last valid index is n - 1. Compare i < n, not i <= n.
// HINT: In largest, start with m = v[0] and walk from index 1 onward. Do not start with 0: what if they are all negative?
#include <assert.h>

int sum(const int v[], int n) {
    int total = 0;
    for (int i = 0; i < n; i++)
        total += v[i];
    return total;
}

int largest(const int v[], int n) {
    int m = v[0];
    for (int i = 1; i < n; i++)
        if (v[i] > m)
            m = v[i];
    return m;
}

int main(void) {
    int v[5] = {1, 2, 3, 4, 5};
    assert(sum(v, 5) == 15);
    assert(largest(v, 5) == 5);

    int negatives[3] = {-7, -2, -9};
    assert(largest(negatives, 3) == -2);
    return 0;
}
