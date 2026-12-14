#include "report.h"

int report_sum(const Stack *s) {
    int total = 0;
    for (int i = 0; i < s->top; i++)
        total += s->items[i];
    return total;
}
