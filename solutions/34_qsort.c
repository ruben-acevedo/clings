// 34 - qsort and void *
//
// The standard library sorts ANY array with a single function:
//   qsort(array, count, size_of_each, comparator);
// Since it does not know the element type, it works with void *: a
// "generic pointer", which points to something of unknown type. You
// supply the comparator, which receives two void * (pointing to two
// elements), converts them to the real type and returns:
//   negative if a comes before b;  0 if they tie;  positive if a comes after.
//
// Trap: "return x - y;" looks clever, but it overflows with extreme
// values (INT_MIN - 1...). The safe way: (x > y) - (x < y).
//
// TASK: 1) compare_int: ascending order;
//       2) compare_player: most points first; on a tie, name in alphabetical order.
// HINT: compare_int: int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y);
// HINT: compare_player: const Player *x = a, *y = b; if the points differ, decide by them (reversed!); otherwise return strcmp(x->name, y->name);
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[16];
    int points;
} Player;

int compare_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int compare_player(const void *a, const void *b) {
    const Player *x = a, *y = b;
    if (x->points != y->points)
        return (x->points < y->points) - (x->points > y->points);
    return strcmp(x->name, y->name);
}

int main(void) {
    int v[] = {5, INT_MAX, -3, INT_MIN, 0, 5};
    qsort(v, 6, sizeof v[0], compare_int);
    assert(v[0] == INT_MIN && v[1] == -3 && v[2] == 0);
    assert(v[3] == 5 && v[4] == 5 && v[5] == INT_MAX);

    Player ps[] = {{"Bia", 30}, {"Alan", 50}, {"Caio", 30}, {"Duda", 70}, {"Ana", 30}};
    qsort(ps, 5, sizeof ps[0], compare_player);
    const char *expected[] = {"Duda", "Alan", "Ana", "Bia", "Caio"};
    for (int i = 0; i < 5; i++)
        assert(strcmp(ps[i].name, expected[i]) == 0);
    return 0;
}
