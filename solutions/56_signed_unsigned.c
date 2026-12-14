// 56 - Signed, unsigned and integer promotions
//
// Mixing signed and unsigned integers is one of C's sneakiest traps:
//   - in an operation between an int and an unsigned (or size_t), the int is
//     CONVERTED to unsigned. -1 becomes the largest unsigned value, so
//     -1 < sizeof(int) is FALSE;
//   - an unsigned is never negative: "i >= 0" is always true, and
//     "for (size_t i = n - 1; i >= 0; i--)" never ends;
//   - "integer promotion": char and short become int before any arithmetic.
//     That usually helps (200 + 100 does not wrap in unsigned char), but it
//     also means 1 << 31 is a shift of a SIGNED int that overflows
//     (undefined behavior). For bit 31, shift an unsigned: 1u << 31.
// The compiler catches most of these (-Wsign-compare and -Wtype-limits are
// part of -Wextra), and here, as always, warnings are errors.
//
// TASK: fix the three functions. Do not just silence the warnings with casts
// that hide the bug: make the code correct.
// HINT: sum_backwards: count down with a condition that can become false: for (size_t i = n; i > 0; i--) using v[i - 1].
// HINT: in_bounds: reject a negative i first; after that, (size_t)i < n is a safe comparison.
// HINT: bit: 1u << n shifts an unsigned, so bit 31 fits.
#include <assert.h>
#include <stddef.h>
#include <stdint.h>

// Sums v walking from the last element to the first.
long sum_backwards(const int *v, size_t n) {
    long total = 0;
    for (size_t i = n; i > 0; i--)
        total += v[i - 1];
    return total;
}

// 1 if i is a valid index into an array of n elements.
int in_bounds(int i, size_t n) {
    return i >= 0 && (size_t)i < n;
}

// A 32-bit value with only bit n set (0 <= n <= 31).
uint32_t bit(int n) {
    return 1u << n;
}

int main(void) {
    assert((size_t)-1 == SIZE_MAX); // what -1 turns into when converted to size_t

    int v[] = {1, 2, 3, 4};
    assert(sum_backwards(v, 4) == 10);
    assert(sum_backwards(v, 0) == 0);

    assert(in_bounds(0, 4) && in_bounds(3, 4));
    assert(!in_bounds(4, 4));
    assert(!in_bounds(-1, 4));

    assert(bit(0) == 1 && bit(4) == 16);
    assert(bit(31) == 0x80000000u);

    unsigned char a = 200, b = 100;
    assert(a + b == 300);              // promoted to int: no wrap
    unsigned char c = (unsigned char)(a + b);
    assert(c == 44);                   // stored back in 8 bits: wraps (300 - 256)
    return 0;
}
