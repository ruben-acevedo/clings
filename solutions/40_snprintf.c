// 40 - Building strings safely: snprintf
//
// sprintf(dest, format, ...) writes formatted text into a string, but it
// does not know the size of the destination: if the text is longer, it writes past the
// buffer. NEVER use sprintf (nor strcpy/strcat) with data whose size
// you do not control.
//
// snprintf(dest, size, format, ...) receives the buffer size and:
//   - never writes more than "size" bytes, and always ends with '\0';
//   - returns how many characters the COMPLETE text would have (without the '\0').
// So, if the returned value is >= size, the text was cut (truncated).
//
// Most common formats: %d int, %ld long, %zu size_t, %f double, %c char,
// %s string, %x hexadecimal, %p pointer, %% the '%' itself.
//
// TASK: fix format_contact so that it never overflows the buffer and returns 1 if the
// text fit entirely, 0 if it was truncated.
// HINT: int n = snprintf(dest, size, "%s <%s>", name, email);
// HINT: It fit if n >= 0 && (size_t)n < size.
#include <assert.h>
#include <stdio.h>
#include <string.h>

// Writes "name <email>" to dest, which has size bytes.
int format_contact(char *dest, size_t size, const char *name, const char *email) {
    int n = snprintf(dest, size, "%s <%s>", name, email);
    return n >= 0 && (size_t)n < size;
}

int main(void) {
    char small[16];

    assert(format_contact(small, sizeof small, "Ana", "a@x.io") == 1);
    assert(strcmp(small, "Ana <a@x.io>") == 0);

    assert(format_contact(small, sizeof small, "Bartholomew", "bartholomew@example.com") == 0);
    assert(strlen(small) == 15); // cut, but still a valid string
    assert(strncmp(small, "Bartholomew <ba", 15) == 0);
    return 0;
}
