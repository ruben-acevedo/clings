// 06 - char is a number
//
// A char takes 1 byte and stores the CODE of the character (ASCII table):
// 'A' is 65, 'B' is 66, ..., 'a' is 97, ..., '0' is 48, '1' is 49...
// Since letters and digits come in sequence, you can do arithmetic with them:
//   'A' + 1 == 'B'        'c' - 'a' == 2        '7' - '0' == 7
//
// TASK: implement the two functions.
// HINT: to_upper: if c is between 'a' and 'z', return c - 'a' + 'A'.
// HINT: digit: subtract '0' from the character.
#include <assert.h>

// If c is a lowercase letter, returns the uppercase one. Otherwise returns c unchanged.
char to_upper(char c) {
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 'A';
    return c;
}

// Converts the character '0'..'9' into the number 0..9.
int digit(char c) {
    return c - '0';
}

int main(void) {
    assert('A' + 1 == 'B');
    assert(to_upper('a') == 'A');
    assert(to_upper('z') == 'Z');
    assert(to_upper('Q') == 'Q');
    assert(to_upper('!') == '!');
    assert(digit('0') == 0);
    assert(digit('7') == 7);
    return 0;
}
