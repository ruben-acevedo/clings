// I AM NOT DONE
// 37 - Functions with a variable number of arguments
//
// printf accepts as many arguments as you want. You can too: declare
// the fixed parameters followed by "..." and use <stdarg.h> to read the rest:
//   va_list ap;
//   va_start(ap, last_fixed_parameter);
//   int x = va_arg(ap, int);     // reads the next one, stating its type
//   va_end(ap);
// The function does NOT know how many arguments came nor of which type: someone has
// to count (here, the count parameter; in printf, the format string). If
// you ask for the wrong type or read past what came, it is undefined behavior.
//
// TASK: 1) sum: adds count integers;
//       2) average: average of count double values (count >= 1).
// HINT: After va_start, a for from 0 to count with total += va_arg(ap, int); and do not forget va_end.
// HINT: In average, read with va_arg(ap, double) and divide the total by count.
#include <assert.h>
#include <stdarg.h>

int sum(int count, ...) {
    (void)count;
    return 0;
}

double average(int count, ...) {
    (void)count;
    return 0;
}

int main(void) {
    assert(sum(0) == 0);
    assert(sum(3, 10, 20, 30) == 60);
    assert(sum(5, 1, 1, 1, 1, 1) == 5);

    assert(average(2, 1.0, 2.0) == 1.5);
    assert(average(4, 1.0, 2.0, 3.0, 4.0) == 2.5);
    return 0;
}
