// I AM NOT DONE
// 28 - Strings on the heap and "who owns it?"
//
// To create a new string on the heap: allocate strlen(s) + 1 bytes (do not
// forget the '\0'!) and copy the contents.
//
// In C, every function that returns allocated memory must make clear WHO
// must free it. The convention is to write that in the function's comment.
// Here, both functions return memory that becomes the caller's:
// main is the one that calls free.
//
// TASK: implement the two functions. If memory runs out, return NULL.
// HINT: duplicate: malloc(strlen(s) + 1), check for NULL, strcpy.
// HINT: concat: malloc(strlen(a) + strlen(b) + 1), strcpy a, strcat b.
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// Returns a copy of s, allocated with malloc. The caller frees it.
char *duplicate(const char *s) {
    (void)s;
    return NULL;
}

// Returns a new string with a followed by b. The caller frees it.
char *concat(const char *a, const char *b) {
    (void)a;
    (void)b;
    return NULL;
}

int main(void) {
    char original[] = "clings";
    char *d = duplicate(original);
    assert(d != NULL && d != original);
    assert(strcmp(d, "clings") == 0);
    original[0] = 'X'; // the copy is independent
    assert(d[0] == 'c');
    free(d);

    char *c = concat("good ", "morning");
    assert(c != NULL && strcmp(c, "good morning") == 0);
    free(c);

    char *v = concat("", "");
    assert(v != NULL && strcmp(v, "") == 0);
    free(v);
    return 0;
}
