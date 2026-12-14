// 39 - Cleaning up on error (the good kind of goto)
//
// A function that takes several resources (memory, files...) must
// give ALL of them back, on ALL exit paths, including the error ones.
// With a return at each failure, it is easy to forget some free.
//
// The pattern used in professional C code (the Linux kernel, for example):
//   - initialize all pointers to NULL;
//   - on each failure, "goto out;";
//   - at the "out:" label, free everything and return the result.
// It works because free(NULL) is allowed and does nothing. It is the only use of
// goto considered good practice: jumping forward, to the cleanup.
//
// alloc() below is a malloc that we can make fail on purpose, to
// test the error paths (in real life almost nobody tests them, and that is
// where bugs hide).
//
// TASK: process leaks memory when some allocation fails. Fix it.
// HINT: Declare int ret = -1; and char *a = NULL, *b = NULL, *c = NULL; at the top. Replace each "return -1" with "goto out".
// HINT: On success, ret = 0. Then, at the out label: free(c); free(b); free(a); return ret;
#include <assert.h>
#include <stdlib.h>

static int fail_at = 0; // which call to alloc should fail (0 = none)
static int calls = 0;

void *alloc(size_t n) {
    if (++calls == fail_at)
        return NULL;
    return malloc(n);
}

// Uses three temporary buffers. Returns 0 on success, -1 if memory ran out.
int process(void) {
    int ret = -1;
    char *a = NULL, *b = NULL, *c = NULL;

    a = alloc(16);
    if (a == NULL)
        goto out;
    b = alloc(32);
    if (b == NULL)
        goto out;
    c = alloc(64);
    if (c == NULL)
        goto out;

    a[0] = b[0] = c[0] = 'x'; // pretends to do some work
    ret = 0;

out:
    free(c);
    free(b);
    free(a);
    return ret;
}

int main(void) {
    for (fail_at = 0; fail_at <= 3; fail_at++) {
        calls = 0;
        int r = process();
        assert(r == (fail_at == 0 ? 0 : -1));
    }
    return 0;
}
