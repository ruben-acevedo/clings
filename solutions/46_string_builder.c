// 46 - Growing text (string builder)
//
// Combine the dynamic vector (29) with strings: a text that grows by itself
// as you append pieces. No more "does the buffer
// have room?". Every modern language has this built in; in C, you build it.
//
// Agreement ("invariant") of the struct, which every function must keep:
//   - data is NULL (empty text, nothing allocated), or points to a block of
//     cap bytes containing a '\0'-terminated string;
//   - len is the length of the text, not counting the '\0'. So len + 1 <= cap.
//
// For the formatted version, the trick is to call vsnprintf TWICE:
//   n = vsnprintf(NULL, 0, fmt, ap)   with size 0 it only COMPUTES how many
//                                     characters the text will have;
//   then, with the room guaranteed, the real vsnprintf at the end of the text.
// A va_list can only be walked once: for the second call, first make
// a copy with va_copy(ap2, ap) (and call va_end on both).
//
// TASK: implement text_append, text_appendf and text_free.
// HINT: First write a helper: static int reserve(Text *t, size_t extra), which guarantees cap >= len + extra + 1, doubling the capacity (start at 16) with realloc. Returns 0 if memory runs out.
// HINT: append: n = strlen(s); reserve(t, n); memcpy(t->data + t->len, s, n + 1); t->len += n;
// HINT: appendf: va_start, va_copy, n = vsnprintf(NULL, 0, fmt, ap), reserve(t, n), vsnprintf(t->data + t->len, n + 1, fmt, ap2), t->len += n, and va_end on both lists.
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    size_t len;
    size_t cap;
} Text;

void text_init(Text *t) {
    t->data = NULL;
    t->len = 0;
    t->cap = 0;
}

// Guarantees room for `extra` more characters besides the '\0'.
static int reserve(Text *t, size_t extra) {
    size_t needed = t->len + extra + 1;
    if (needed <= t->cap)
        return 1;
    size_t new_cap = t->cap == 0 ? 16 : t->cap * 2;
    while (new_cap < needed)
        new_cap *= 2;
    char *p = realloc(t->data, new_cap);
    if (p == NULL)
        return 0;
    t->data = p;
    t->cap = new_cap;
    return 1;
}

// Appends s to the end. Returns 1, or 0 if memory runs out.
int text_append(Text *t, const char *s) {
    size_t n = strlen(s);
    if (!reserve(t, n))
        return 0;
    memcpy(t->data + t->len, s, n + 1);
    t->len += n;
    return 1;
}

// Like text_append, but with a printf-style format.
int text_appendf(Text *t, const char *fmt, ...) {
    va_list ap, ap2;
    va_start(ap, fmt);
    va_copy(ap2, ap);
    int n = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);
    int ok = n >= 0 && reserve(t, (size_t)n);
    if (ok) {
        vsnprintf(t->data + t->len, (size_t)n + 1, fmt, ap2);
        t->len += (size_t)n;
    }
    va_end(ap2);
    return ok;
}

// Frees the memory and leaves the text empty.
void text_free(Text *t) {
    free(t->data);
    text_init(t);
}

int main(void) {
    Text t;
    text_init(&t);

    assert(text_append(&t, "Hello"));
    assert(text_append(&t, ", "));
    assert(text_append(&t, "world"));
    assert(text_append(&t, ""));
    assert(strcmp(t.data, "Hello, world") == 0);
    assert(t.len == strlen("Hello, world"));

    assert(text_appendf(&t, "! %d + %d = %d", 2, 3, 2 + 3));
    assert(strcmp(t.data, "Hello, world! 2 + 3 = 5") == 0);

    text_free(&t);
    assert(t.data == NULL && t.len == 0 && t.cap == 0);

    for (int i = 0; i < 1000; i++)
        assert(text_appendf(&t, "%d,", i));
    assert(strncmp(t.data, "0,1,2,3,", 8) == 0);
    assert(t.len == 3890); // 10*2 + 90*3 + 900*4 characters
    assert(strcmp(t.data + t.len - 8, "998,999,") == 0);
    assert(t.len + 1 <= t.cap);

    text_free(&t);
    return 0;
}
