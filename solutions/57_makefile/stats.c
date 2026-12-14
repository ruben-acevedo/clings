#include "stats.h"

double mean(const int *v, int n) {
    long total = 0;
    for (int i = 0; i < n; i++)
        total += v[i];
    return (double)total / n;
}

int maximum(const int *v, int n) {
    int m = v[0];
    for (int i = 1; i < n; i++)
        if (v[i] > m)
            m = v[i];
    return m;
}
