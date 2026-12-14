// 55 - Reading lines of any length
//
// fgets(buf, size, f) reads at most size - 1 characters. If the line is
// longer, the rest stays in the file for the next call, and a naive program
// splits the line in two without noticing. You can tell by looking at the end
// of what was read: if there is no '\n', either the line did not fit or the
// file ended without a final '\n'.
//
// A robust reader grows a heap buffer (exercise 29) until it finds the '\n'.
// POSIX systems have getline() for this; here you write your own with fgetc,
// which is plain standard C.
//
// stdin is a FILE * like any other: read_line(stdin) reads what the user
// types (or what was redirected in: ./prog < input.txt). The tests use a
// temporary file in its place.
//
// TASK: implement read_line according to its comment.
// HINT: Start with size_t cap = 16, len = 0 and char *buf = malloc(cap). Loop: int c = fgetc(f); stop on EOF or '\n'.
// HINT: Before storing a character, make sure len + 1 < cap (room for it and for the '\0'); if not, double cap with realloc through a temporary pointer.
// HINT: If you hit EOF having read nothing (c == EOF and len == 0), free the buffer and return NULL. Otherwise end with '\0' and return buf.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Reads one line from f and returns it in a new heap block, without the '\n'.
// The caller frees it. Returns NULL at end of file (or if memory runs out).
// The last line is returned even if the file does not end with '\n'.
char *read_line(FILE *f) {
    size_t cap = 16, len = 0;
    char *buf = malloc(cap);
    if (buf == NULL)
        return NULL;
    int c;
    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (len + 1 >= cap) {
            char *p = realloc(buf, cap * 2);
            if (p == NULL) {
                free(buf);
                return NULL;
            }
            buf = p;
            cap *= 2;
        }
        buf[len++] = (char)c;
    }
    if (c == EOF && len == 0) {
        free(buf);
        return NULL;
    }
    buf[len] = '\0';
    return buf;
}

int main(void) {
    FILE *f = tmpfile();
    assert(f != NULL);
    fputs("first\n\n", f);
    for (int i = 0; i < 1000; i++)
        fputc('a' + i % 26, f);
    fputs("\nlast line without newline", f);
    rewind(f);

    char *l = read_line(f);
    assert(l != NULL && strcmp(l, "first") == 0);
    free(l);

    l = read_line(f);
    assert(l != NULL && strcmp(l, "") == 0); // an empty line is not the end of the file
    free(l);

    l = read_line(f);
    assert(l != NULL && strlen(l) == 1000); // much longer than the initial buffer
    assert(l[0] == 'a' && l[999] == 'a' + 999 % 26);
    free(l);

    l = read_line(f);
    assert(l != NULL && strcmp(l, "last line without newline") == 0);
    free(l);

    assert(read_line(f) == NULL);
    assert(read_line(f) == NULL); // stays at the end
    fclose(f);
    return 0;
}
