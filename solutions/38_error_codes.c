// 38 - Error handling
//
// C has no exceptions. The convention is: the function RETURNS a code saying whether
// it succeeded, and delivers the result through an output parameter. The caller is
// required to check the code. An enum makes the codes readable.
//
// Many library functions report errors through the global variable errno
// (<errno.h>). Important example: strtol, the correct way to convert
// text into a number (atoi reports no errors at all!):
//   char *end;
//   errno = 0;
//   long v = strtol(text, &end, 10);   // base 10
//   - end now points to the first character NOT converted;
//   - if end == text, nothing was converted;
//   - if *end != '\0', there is garbage left after the number;
//   - if errno == ERANGE, the number did not fit in a long.
//
// TASK: implement parse, following the contract in its comment.
// HINT: Test in this order: empty text; strtol; format (end == text or *end != '\0'); range (errno == ERANGE, or v outside INT_MIN..INT_MAX).
// HINT: Only write to *out on the success path.
#include <assert.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

typedef enum { OK, ERR_EMPTY, ERR_FORMAT, ERR_RANGE } Status;

// Converts text (base 10) into an int and stores it in *out.
// Returns OK, or: ERR_EMPTY if text is "", ERR_FORMAT if it is not an
// integer from start to end, ERR_RANGE if it does not fit in an int.
// On error, *out is not changed.
Status parse(const char *text, int *out) {
    if (*text == '\0')
        return ERR_EMPTY;
    char *end;
    errno = 0;
    long v = strtol(text, &end, 10);
    if (end == text || *end != '\0')
        return ERR_FORMAT;
    if (errno == ERANGE || v < INT_MIN || v > INT_MAX)
        return ERR_RANGE;
    *out = (int)v;
    return OK;
}

int main(void) {
    int n = 0;
    assert(parse("42", &n) == OK && n == 42);
    assert(parse("-17", &n) == OK && n == -17);

    assert(parse("", &n) == ERR_EMPTY);
    assert(parse("abc", &n) == ERR_FORMAT);
    assert(parse("12abc", &n) == ERR_FORMAT);
    assert(parse("3000000000", &n) == ERR_RANGE);
    assert(parse("99999999999999999999999", &n) == ERR_RANGE);
    assert(n == -17); // the errors did not touch n
    return 0;
}
