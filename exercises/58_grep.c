// I AM NOT DONE
// 58 - Project: a small grep
//
// Time to put the last few exercises together into a real command-line tool:
//   grep [-i] [-v] [-n] [-c] PATTERN
// It reads lines from its input and prints the ones that contain PATTERN:
//   -i  ignore case ("error" matches "ERROR");
//   -v  invert: print the lines that do NOT contain it;
//   -n  prefix each printed line with its line number and ':' ("3:text");
//   -c  print only how many lines were selected, instead of the lines.
// Options come before the pattern, in any order; there is exactly one pattern.
//
// As in exercise 54, the program is a function: run receives argc/argv, an
// input FILE * and an output FILE *, and returns the exit code. It follows
// grep's real convention: 0 if some line was selected, 1 if none was, 2 on a
// usage error (and then it prints nothing).
// To make it a real program you would only need:
//   int main(int argc, char **argv) { return run(argc, argv, stdin, stdout); }
//
// No skeleton this time, only the signature. Reuse read_line from 55 (copy it)
// and write a "contains" that can ignore case with tolower from <ctype.h>
// (standard C has no case-insensitive strstr).
//
// TASK: implement run (and whatever helpers you need).
// HINT: Parse the options first into four flags and find the pattern. An unknown option, a missing pattern or an extra word after the pattern returns 2.
// HINT: contains(line, pattern, ignore_case): for each starting position in line, compare character by character (through tolower when ignoring case). An empty pattern matches every line.
// HINT: Loop with read_line, counting lines from 1. A line is selected when contains(...) != invert. With -c, print only the count at the end: fprintf(out, "%d\n", selected).
// HINT: Free every line read_line gives you.
#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// grep [-i] [-v] [-n] [-c] PATTERN, reading in and writing to out.
// Returns 0 if some line was selected, 1 if none, 2 on a usage error.
int run(int argc, char **argv, FILE *in, FILE *out) {
    (void)argc;
    (void)argv;
    (void)in;
    (void)out;
    return 2;
}

// Runs grep with input as its input and stores what it printed in result.
static int grep(const char *input, char *result, size_t size, int argc, char **argv) {
    FILE *in = tmpfile(), *out = tmpfile();
    assert(in != NULL && out != NULL);
    fputs(input, in);
    rewind(in);
    int rc = run(argc, argv, in, out);
    rewind(out);
    size_t n = fread(result, 1, size - 1, out);
    result[n] = '\0';
    fclose(in);
    fclose(out);
    return rc;
}

int main(void) {
    const char *log = "boot ok\nERROR: disk\nuser login\nerror: net\nshutdown\n";
    char r[256];

    char *plain[] = {"grep", "error", NULL};
    assert(grep(log, r, sizeof r, 2, plain) == 0);
    assert(strcmp(r, "error: net\n") == 0);

    char *icase[] = {"grep", "-i", "error", NULL};
    assert(grep(log, r, sizeof r, 3, icase) == 0);
    assert(strcmp(r, "ERROR: disk\nerror: net\n") == 0);

    char *numbered[] = {"grep", "-n", "-i", "ERROR", NULL};
    assert(grep(log, r, sizeof r, 4, numbered) == 0);
    assert(strcmp(r, "2:ERROR: disk\n4:error: net\n") == 0);

    char *inverted[] = {"grep", "-v", "-n", "o", NULL};
    assert(grep(log, r, sizeof r, 4, inverted) == 0);
    assert(strcmp(r, "2:ERROR: disk\n") == 0);

    char *counted[] = {"grep", "-c", "o", NULL};
    assert(grep(log, r, sizeof r, 3, counted) == 0);
    assert(strcmp(r, "4\n") == 0);

    char *nothing[] = {"grep", "xyz", NULL};
    assert(grep(log, r, sizeof r, 2, nothing) == 1);
    assert(strcmp(r, "") == 0);

    char *count_nothing[] = {"grep", "-c", "xyz", NULL};
    assert(grep(log, r, sizeof r, 3, count_nothing) == 1);
    assert(strcmp(r, "0\n") == 0);

    char *empty[] = {"grep", "", NULL}; // an empty pattern matches every line
    assert(grep(log, r, sizeof r, 2, empty) == 0);
    assert(strcmp(r, log) == 0);

    char *last[] = {"grep", "b", NULL};
    assert(grep("a\nb", r, sizeof r, 2, last) == 0); // last line without '\n'
    assert(strcmp(r, "b\n") == 0);

    char *no_pattern[] = {"grep", "-i", NULL};
    char *unknown[] = {"grep", "-x", "a", NULL};
    char *extra[] = {"grep", "a", "b", NULL};
    assert(grep(log, r, sizeof r, 2, no_pattern) == 2 && strcmp(r, "") == 0);
    assert(grep(log, r, sizeof r, 3, unknown) == 2 && strcmp(r, "") == 0);
    assert(grep(log, r, sizeof r, 3, extra) == 2 && strcmp(r, "") == 0);
    return 0;
}
