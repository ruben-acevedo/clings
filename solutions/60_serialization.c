// 60 - Serialization: bytes, endianness and type punning
//
// Exercise 42 wrote structs straight to disk and warned that the result depends
// on the machine. A portable format fixes, byte by byte, how each value is stored:
//   - ENDIANNESS: the uint32_t 0x11223344 is 4 bytes. "Big-endian" stores the
//     most significant byte first (11 22 33 44); "little-endian" (x86 and, in
//     practice, ARM) stores 44 33 22 11. Network protocols and most file
//     formats pick one explicitly, usually big-endian.
//   - With shifts and masks you place each byte yourself, and the code
//     produces the same bytes on ANY machine:
//       out[0] = (uint8_t)(x >> 24);   ...   x = (uint32_t)in[0] << 24 | ...
//   - No padding: the fields go one right after the other, in a documented order.
//
// Reading the bits of a float as an integer ("type punning") with a cast such
// as *(uint32_t *)&f breaks the "strict aliasing" rule: the compiler may
// assume that a uint32_t * and a float * never point to the same place, and
// optimize your code into nonsense. The correct way is memcpy (compilers
// turn it into a single instruction).
//
// TASK: implement put_u32, get_u32, float_bits, pack and unpack.
// HINT: put_u32: out[0] = (uint8_t)(x >> 24); out[1] = (uint8_t)(x >> 16); and so on down to out[3] = (uint8_t)x;
// HINT: get_u32: convert each byte to uint32_t BEFORE shifting (a uint8_t is promoted to int, and in[0] << 24 can overflow an int).
// HINT: float_bits: uint32_t u; memcpy(&u, &f, sizeof u); return u;
// HINT: pack: put_u32 of the id at out, put_u32 of the float's bits at out + 4, flags at out[8]. unpack does the reverse, with memcpy from a uint32_t back into the float.
#include <assert.h>
#include <stdint.h>
#include <string.h>

enum { READING_SIZE = 9 };

typedef struct {
    uint32_t id;
    float value;
    uint8_t flags;
} Reading;

// Writes x in big-endian order into out[0..3].
void put_u32(uint8_t *out, uint32_t x) {
    out[0] = (uint8_t)(x >> 24);
    out[1] = (uint8_t)(x >> 16);
    out[2] = (uint8_t)(x >> 8);
    out[3] = (uint8_t)x;
}

// Reads a big-endian uint32_t from in[0..3].
uint32_t get_u32(const uint8_t *in) {
    return ((uint32_t)in[0] << 24) | ((uint32_t)in[1] << 16) | ((uint32_t)in[2] << 8) | in[3];
}

// The IEEE 754 bits of f.
uint32_t float_bits(float f) {
    uint32_t u;
    memcpy(&u, &f, sizeof u);
    return u;
}

// Writes r in the portable format: id (4 bytes, big-endian), value (the 4
// bytes of its bits, big-endian), flags (1 byte). READING_SIZE bytes in total.
void pack(const Reading *r, uint8_t *out) {
    put_u32(out, r->id);
    put_u32(out + 4, float_bits(r->value));
    out[8] = r->flags;
}

// The reverse of pack.
void unpack(const uint8_t *in, Reading *r) {
    r->id = get_u32(in);
    uint32_t bits = get_u32(in + 4);
    memcpy(&r->value, &bits, sizeof bits);
    r->flags = in[8];
}

int main(void) {
    uint8_t b[4] = {0};
    put_u32(b, 0x11223344u);
    assert(b[0] == 0x11 && b[1] == 0x22 && b[2] == 0x33 && b[3] == 0x44);
    assert(get_u32(b) == 0x11223344u);
    const uint8_t high[4] = {0xFF, 0x00, 0x00, 0x01};
    assert(get_u32(high) == 0xFF000001u);

    assert(float_bits(1.0f) == 0x3F800000u);
    assert(float_bits(-2.0f) == 0xC0000000u);

    Reading r = {.id = 7, .value = 1.5f, .flags = 0x81};
    uint8_t buf[READING_SIZE] = {0};
    pack(&r, buf);
    const uint8_t expected[READING_SIZE] = {0, 0, 0, 7, 0x3F, 0xC0, 0, 0, 0x81};
    assert(memcmp(buf, expected, READING_SIZE) == 0); // the same bytes on any machine

    Reading back = {0};
    unpack(buf, &back);
    assert(back.id == 7 && back.value == 1.5f && back.flags == 0x81);

    assert(sizeof(Reading) > READING_SIZE); // in memory the struct has padding; the format has none
    return 0;
}
