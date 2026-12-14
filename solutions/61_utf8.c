// 61 - UTF-8: text beyond ASCII
//
// ASCII has only 128 characters. Unicode gives a number (a "code point") to
// every character of every writing system: 'A' is U+0041, e with an acute
// accent is U+00E9, the euro sign is U+20AC, the grinning face emoji is
// U+1F600. UTF-8, the encoding used almost everywhere, stores each code point
// in 1 to 4 bytes:
//   U+0000..U+007F     0xxxxxxx                              (ASCII unchanged)
//   U+0080..U+07FF     110xxxxx 10xxxxxx
//   U+0800..U+FFFF     1110xxxx 10xxxxxx 10xxxxxx
//   U+10000..U+10FFFF  11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
// The x bits, read left to right, are the code point. The first byte tells how
// long the sequence is; the following ones always start with the bits 10.
//
// Consequences: strlen counts BYTES, not characters, and s[i] may be half a
// character. Programs that receive text from outside must also reject INVALID
// sequences (a bad first byte, missing or wrong continuation bytes, or an
// "overlong" encoding that uses more bytes than needed): attackers use them
// to sneak characters past filters.
//
// The tests write the bytes with \x escapes so you see exactly what is in
// memory: "\xC3\xA9" is the e with an acute accent.
//
// TASK: 1) implement utf8_decode according to its comment;
//       2) implement utf8_length using it.
// HINT: Look at the first byte b (as unsigned char): b < 0x80 is 1 byte and cp = b. (b & 0xE0) == 0xC0: 2 bytes, cp starts as b & 0x1F. (b & 0xF0) == 0xE0: 3 bytes, b & 0x0F. (b & 0xF8) == 0xF0: 4 bytes, b & 0x07. Anything else is invalid.
// HINT: For each following byte c: if (c & 0xC0) != 0x80 it is invalid (this also catches the '\0' of a string that ends too early); otherwise cp = (cp << 6) | (c & 0x3F).
// HINT: To reject overlong encodings, the result must be at least the smallest code point of its length: 0x80, 0x800 or 0x10000. Also reject cp > 0x10FFFF.
// HINT: utf8_length: while *s != '\0', call utf8_decode; return -1 if it fails, otherwise advance s by the length it returned and count one character.
#include <assert.h>
#include <stdint.h>
#include <string.h>

// Decodes the character at the start of s (s is not empty). On success,
// stores the code point in *cp and returns how many bytes it used (1 to 4).
// Returns 0 if the sequence is invalid.
int utf8_decode(const char *s, uint32_t *cp) {
    const unsigned char *p = (const unsigned char *)s;
    int len;
    uint32_t c, min;
    if (p[0] < 0x80) {
        *cp = p[0];
        return 1;
    } else if ((p[0] & 0xE0) == 0xC0) {
        len = 2, c = p[0] & 0x1F, min = 0x80;
    } else if ((p[0] & 0xF0) == 0xE0) {
        len = 3, c = p[0] & 0x0F, min = 0x800;
    } else if ((p[0] & 0xF8) == 0xF0) {
        len = 4, c = p[0] & 0x07, min = 0x10000;
    } else {
        return 0;
    }
    for (int i = 1; i < len; i++) {
        if ((p[i] & 0xC0) != 0x80)
            return 0;
        c = (c << 6) | (p[i] & 0x3F);
    }
    if (c < min || c > 0x10FFFF)
        return 0;
    *cp = c;
    return len;
}

// Number of characters (code points) in s, or -1 if s is not valid UTF-8.
long utf8_length(const char *s) {
    long n = 0;
    while (*s != '\0') {
        uint32_t cp;
        int len = utf8_decode(s, &cp);
        if (len == 0)
            return -1;
        s += len;
        n++;
    }
    return n;
}

int main(void) {
    uint32_t cp = 0;
    assert(utf8_decode("A", &cp) == 1 && cp == 0x41);
    assert(utf8_decode("\xC3\xA9", &cp) == 2 && cp == 0xE9);
    assert(utf8_decode("\xE2\x82\xAC", &cp) == 3 && cp == 0x20AC);
    assert(utf8_decode("\xF0\x9F\x98\x80", &cp) == 4 && cp == 0x1F600);

    assert(utf8_decode("\x80", &cp) == 0);             // a continuation byte cannot start a character
    assert(utf8_decode("\xC3", &cp) == 0);             // cut short: the string ends
    assert(utf8_decode("\xC3\x41", &cp) == 0);         // the second byte is not a continuation
    assert(utf8_decode("\xC1\x81", &cp) == 0);         // overlong: 'A' disguised in 2 bytes
    assert(utf8_decode("\xFF", &cp) == 0);             // no valid first byte looks like this
    assert(utf8_decode("\xF4\x90\x80\x80", &cp) == 0); // above U+10FFFF

    const char *word = "caf\xC3\xA9"; // "cafe" with an accent on the e
    assert(strlen(word) == 5);        // bytes
    assert(utf8_length(word) == 4);   // characters
    assert(utf8_length("") == 0);
    assert(utf8_length("a\xE2\x82\xAC b\xF0\x9F\x98\x80") == 5);
    assert(utf8_length("ok\xC3") == -1);
    return 0;
}
