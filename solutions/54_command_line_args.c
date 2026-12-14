// 54 - Command-line arguments
//
// main can receive the words typed after the program name:
//   int main(int argc, char **argv)
// argc is how many there are; argv[0] is the program name, argv[1]..argv[argc-1]
// are the arguments, and argv[argc] is NULL. For "./tail -n 5 log.txt":
//   argv[0] = "./tail"  argv[1] = "-n"  argv[2] = "5"  argv[3] = "log.txt"
// They are always strings: a number has to be converted (strtol, exercise 38).
//
// The return value of main is the program's EXIT CODE: 0 means success,
// anything else means failure (EXIT_SUCCESS and EXIT_FAILURE, in <stdlib.h>).
// The shell shows it in $?, and scripts use it to decide what to do next.
//
// To make it testable, the real work goes in a function that receives argc and
// argv like main does; the tests below call it with made-up argument lists.
//
// TASK: implement parse_args for a program used like
//   tail [-n COUNT] [-q] FILE
// Rules:
//   - "-n" must be followed by an integer >= 0 (default count: 10);
//   - "-q" turns quiet mode on (default: off);
//   - exactly one FILE (a word that does not start with '-');
//   - anything else (unknown option, "-n" without a valid number, zero or
//     two files) is an error.
// Options and the file may come in any order.
// HINT: Fill in the defaults first, then walk with for (int i = 1; i < argc; i++) comparing argv[i] with strcmp.
// HINT: For "-n": check that i + 1 < argc, then convert argv[++i] with strtol, checking end, errno and the sign as in exercise 38.
// HINT: A word that does not start with '-' is the file: if o->file is already set, it is a second file (error). At the end, no file is an error too.
#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    long count;
    int quiet;
    const char *file;
} Options;

// Fills *o from the arguments. Returns 0, or -1 on a usage error
// (in that case *o may be half filled).
int parse_args(int argc, char **argv, Options *o) {
    o->count = 10;
    o->quiet = 0;
    o->file = NULL;
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "-n") == 0) {
            if (i + 1 >= argc)
                return -1;
            char *end;
            errno = 0;
            long v = strtol(argv[++i], &end, 10);
            if (end == argv[i] || *end != '\0' || errno == ERANGE || v < 0)
                return -1;
            o->count = v;
        } else if (strcmp(a, "-q") == 0) {
            o->quiet = 1;
        } else if (a[0] == '-' || o->file != NULL) {
            return -1;
        } else {
            o->file = a;
        }
    }
    return o->file != NULL ? 0 : -1;
}

int main(void) {
    Options o;

    char *a1[] = {"tail", "log.txt", NULL};
    assert(parse_args(2, a1, &o) == 0);
    assert(o.count == 10 && !o.quiet && strcmp(o.file, "log.txt") == 0);

    char *a2[] = {"tail", "-n", "5", "-q", "log.txt", NULL};
    assert(parse_args(5, a2, &o) == 0);
    assert(o.count == 5 && o.quiet && strcmp(o.file, "log.txt") == 0);

    char *a3[] = {"tail", "-q", "data.csv", "-n", "0", NULL}; // options after the file
    assert(parse_args(5, a3, &o) == 0);
    assert(o.count == 0 && o.quiet && strcmp(o.file, "data.csv") == 0);

    char *no_file[] = {"tail", NULL};
    char *two_files[] = {"tail", "a.txt", "b.txt", NULL};
    char *unknown[] = {"tail", "-x", "a.txt", NULL};
    char *no_number[] = {"tail", "a.txt", "-n", NULL};
    char *not_number[] = {"tail", "-n", "five", "a.txt", NULL};
    char *negative[] = {"tail", "-n", "-3", "a.txt", NULL};
    assert(parse_args(1, no_file, &o) == -1);
    assert(parse_args(3, two_files, &o) == -1);
    assert(parse_args(3, unknown, &o) == -1);
    assert(parse_args(3, no_number, &o) == -1);
    assert(parse_args(4, not_number, &o) == -1);
    assert(parse_args(4, negative, &o) == -1);
    return 0;
}
