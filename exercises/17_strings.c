// I AM NOT DONE
// 17 - Strings
//
// C has no "string" type. A string is an array of char terminated by the
// '\0' character (code zero). "abc" takes 4 bytes: 'a' 'b' 'c' '\0'.
// Whoever walks a string does not know its size in advance: it goes on until it finds
// the '\0'. If the '\0' is missing, the function keeps reading someone else's memory.
// size_t is the unsigned integer type used for sizes and indexes.
//
// TASK: implement the two functions without using <string.h>.
// HINT: my_strlen: count positions while s[n] != '\0'.
// HINT: count_char: walk the same way, adding 1 when s[i] == c.
#include <assert.h>
#include <stddef.h>

// Number of characters before the '\0'.
size_t my_strlen(const char *s) {
    (void)s;
    return 0;
}

// How many times the character c appears in s.
int count_char(const char *s, char c) {
    (void)s;
    (void)c;
    return 0;
}

int main(void) {
    assert(sizeof("abc") == 4); // three letters + '\0'

    assert(my_strlen("") == 0);
    assert(my_strlen("clings") == 6);

    assert(count_char("banana", 'a') == 3);
    assert(count_char("banana", 'x') == 0);
    return 0;
}
