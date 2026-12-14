// 41 - Text files
//
// Files are accessed through a FILE *:
//   FILE *f = fopen("grades.txt", "r");  // "r" reads, "w" creates/overwrites, "a" appends
//   if (f == NULL) { ...did not open: ALWAYS check... }
//   ...
//   fclose(f);                           // always close
// To write: fprintf(f, format, ...), just like printf.
// To read:
//   fgets(line, sizeof line, f)     reads a line (with the '\n'); returns NULL at the end;
//   fgetc(f)                        reads a character; returns EOF at the end;
//   fscanf(f, "%d", &x)             reads in the format; returns how many items it read.
// The keyboard and the screen are FILE * too: stdin, stdout and stderr. Reading a
// line typed by the user is fgets(line, sizeof line, stdin).
//
// Here we use tmpfile(), which creates a temporary file already open for
// reading and writing, and rewind(f), which goes back to the start of the file.
//
// TASK: 1) save: writes each grade on its own line;
//       2) count_lines: how many '\n' there are in the file;
//       3) read_sum: reads all the integers, returns the sum and stores in *count how many it read.
// HINT: save: fprintf(f, "%d\n", grades[i]) in a for.
// HINT: count_lines: int c; while ((c = fgetc(f)) != EOF) if (c == '\n') lines++;  (c is an int, not a char, so EOF fits)
// HINT: read_sum: int x; while (fscanf(f, "%d", &x) == 1) { sum += x; (*count)++; }
#include <assert.h>
#include <stdio.h>

void save(FILE *f, const int *grades, int n) {
    for (int i = 0; i < n; i++)
        fprintf(f, "%d\n", grades[i]);
}

int count_lines(FILE *f) {
    int lines = 0;
    int c;
    while ((c = fgetc(f)) != EOF)
        if (c == '\n')
            lines++;
    return lines;
}

int read_sum(FILE *f, int *count) {
    int sum = 0, x;
    *count = 0;
    while (fscanf(f, "%d", &x) == 1) {
        sum += x;
        (*count)++;
    }
    return sum;
}

int main(void) {
    FILE *f = tmpfile();
    assert(f != NULL);

    int grades[] = {7, 10, 4, 9};
    save(f, grades, 4);

    rewind(f);
    assert(count_lines(f) == 4);

    rewind(f);
    int count = -1;
    assert(read_sum(f, &count) == 30);
    assert(count == 4);

    fclose(f);
    return 0;
}
