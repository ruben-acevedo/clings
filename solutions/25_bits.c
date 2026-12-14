// 25 - Bit operations
//
// Operators that work bit by bit:
//   a & b   AND        a | b   OR         a ^ b   exclusive OR
//   ~a      inverts    a << n  shifts left        a >> n  shifts right
// Classic use: storing several yes/no options ("flags") in a single integer,
// one bit for each. 1 << 0 is 001, 1 << 1 is 010, 1 << 2 is 100.
//   set:       flags | bit          clear:     flags & ~bit
//   toggle:    flags ^ bit          test:      (flags & bit) != 0
//
// <stdint.h> brings exact-size integers (uint8_t, uint32_t, int64_t...)
// and <stdbool.h> brings bool, true and false.
//
// TASK: implement the six functions.
// HINT: The first four are the formulas from the lesson above.
// HINT: count_bits: while x != 0, add (x & 1) and do x >>= 1.
// HINT: power_of_2: a power of 2 has exactly one bit set. (x & (x - 1)) clears the lowest set bit.
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

enum { READ = 1 << 0, WRITE = 1 << 1, EXECUTE = 1 << 2 };

uint32_t set(uint32_t flags, uint32_t bit) {
    return flags | bit;
}

uint32_t clear(uint32_t flags, uint32_t bit) {
    return flags & ~bit;
}

uint32_t toggle(uint32_t flags, uint32_t bit) {
    return flags ^ bit;
}

bool has(uint32_t flags, uint32_t bit) {
    return (flags & bit) != 0;
}

// How many bits of x are 1.
int count_bits(uint32_t x) {
    int total = 0;
    while (x != 0) {
        total += x & 1;
        x >>= 1;
    }
    return total;
}

bool power_of_2(uint32_t x) {
    return x != 0 && (x & (x - 1)) == 0;
}

int main(void) {
    assert(((0xABCD >> 8) & 0xFF) == 0xAB); // extracts the second byte

    uint32_t p = 0;
    p = set(p, READ);
    p = set(p, EXECUTE);
    assert(p == 5);
    assert(has(p, READ) && !has(p, WRITE) && has(p, EXECUTE));

    p = clear(p, READ);
    assert(p == 4);
    p = clear(p, READ); // clearing again changes nothing
    assert(p == 4);

    p = toggle(p, WRITE);
    assert(p == 6);
    p = toggle(p, WRITE);
    assert(p == 4);

    assert(count_bits(0) == 0);
    assert(count_bits(0xFF) == 8);
    assert(count_bits(0x80000001u) == 2);

    assert(power_of_2(1) && power_of_2(64));
    assert(!power_of_2(0) && !power_of_2(6));
    return 0;
}
