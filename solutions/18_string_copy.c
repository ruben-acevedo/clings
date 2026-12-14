// 18 - Copying strings (and the room for the '\0')
//
// To copy a string you must copy character by character, UP TO AND
// INCLUDING the '\0'. The destination needs room for all of that: a string
// of 6 letters needs a buffer of at least 7 bytes.
// Writing past the end of the buffer ("buffer overflow") is the root of many
// of the most famous security flaws in history.
//
// TASK: 1) implement copy;
//       2) fix the size of buf in main.
// HINT: copy: copy while src[i] != '\0' and, after leaving the loop, write the '\0' to dest[i].
// HINT: "clings" has 6 letters + 1 terminator.
#include <assert.h>
#include <stddef.h>

// Copies src (including the '\0') to dest.
void copy(char *dest, const char *src) {
    size_t i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int main(void) {
    char buf[7];
    copy(buf, "clings");
    assert(buf[0] == 'c' && buf[5] == 's');
    assert(buf[6] == '\0');

    char empty[1];
    copy(empty, "");
    assert(empty[0] == '\0');
    return 0;
}
