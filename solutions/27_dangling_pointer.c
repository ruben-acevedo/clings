// 27 - Dangling pointers
//
// A "dangling" pointer points to memory that is no longer valid.
// The two classic forms:
//   1) returning the address of a LOCAL variable: it dies at the return, and the
//      pointer now points to garbage;
//   2) using the memory AFTER the free ("use after free").
// Both are serious and treacherous bugs: sometimes they seem to work.
//
// snprintf(buf, size, format, ...) works like printf, but writes
// into the string buf (more in exercise 40).
//
// TASK: 1) greeting returns the address of a local array. Make it return
//          heap memory (the caller already calls free);
//       2) in main, the value of *p is read after the free. Reorder.
// HINT: Replace "char buf[64];" with char *buf = malloc(64); and check that it is not NULL.
// HINT: Do the assert(*p == 7) before the free(p).
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *greeting(const char *name) {
    char *buf = malloc(64);
    assert(buf != NULL);
    snprintf(buf, 64, "Hello, %s!", name);
    return buf;
}

int main(void) {
    char *s = greeting("Ana");
    assert(strcmp(s, "Hello, Ana!") == 0);
    free(s);

    int *p = malloc(sizeof *p);
    assert(p != NULL);
    *p = 7;
    assert(*p == 7);
    free(p);
    return 0;
}
