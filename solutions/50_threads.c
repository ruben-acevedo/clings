// 50 - Threads
//
// A thread is a line of execution. With several, the program does things at
// the same time, using all the processor's cores. With <pthread.h>:
//   pthread_t t;
//   pthread_create(&t, NULL, function, argument);   // starts running function(argument)
//   pthread_join(t, NULL);                          // waits for it to finish
// The thread function always has the shape  void *function(void *arg): the
// argument arrives as a void *, and you convert it to the real type.
//
// All threads see the SAME memory. If two change the same
// variable at the same time, you get a "race condition": counter++ is three
// steps (read, add, write), and two interleaved threads lose
// increments. The result changes on every run, the worst kind of bug.
// Two ways out:
//   a) do not share: each thread works only on its own data
//      (part 1: each one sums its own slice and stores the result in its Task);
//   b) protect the data with a MUTEX: only one thread at a time between lock and unlock
//      (part 2):  pthread_mutex_lock(&lock); ... pthread_mutex_unlock(&lock);
//
// TASK: 1) sum_slice: sums v[begin..end) and stores it in t->sum;
//       2) parallel_sum: splits the array into nthreads slices, creates one
//          thread for each, waits for all of them and adds up the results;
//       3) increment: protect the counter with the mutex.
// HINT: sum_slice: Task *t = arg; do the for and store t->sum; return NULL.
// HINT: parallel_sum: arrays pthread_t th[MAX_THREADS] and Task ts[MAX_THREADS]. Slice i goes from (long)i * n / nthreads to (long)(i + 1) * n / nthreads. One for creates them all; ANOTHER for joins and accumulates ts[i].sum.
// HINT: Do not join inside the same for as the create: the threads would run one at a time.
#include <assert.h>
#include <pthread.h>
#include <stdlib.h>

enum { MAX_THREADS = 16 };

typedef struct {
    const int *v;
    int begin, end; // the slice [begin, end)
    long sum;       // this thread's result
} Task;

void *sum_slice(void *arg) {
    Task *t = arg;
    long sum = 0;
    for (int i = t->begin; i < t->end; i++)
        sum += t->v[i];
    t->sum = sum;
    return NULL;
}

// Sums the n elements of v using nthreads threads (1 <= nthreads <= MAX_THREADS).
long parallel_sum(const int *v, int n, int nthreads) {
    pthread_t th[MAX_THREADS];
    Task ts[MAX_THREADS];
    for (int i = 0; i < nthreads; i++) {
        ts[i].v = v;
        ts[i].begin = (int)((long)i * n / nthreads);
        ts[i].end = (int)((long)(i + 1) * n / nthreads);
        ts[i].sum = 0;
        int rc = pthread_create(&th[i], NULL, sum_slice, &ts[i]);
        assert(rc == 0);
    }
    long total = 0;
    for (int i = 0; i < nthreads; i++) {
        pthread_join(th[i], NULL);
        total += ts[i].sum;
    }
    return total;
}

static long counter = 0;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *increment(void *arg) {
    (void)arg;
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(void) {
    enum { N = 1000000 };
    int *v = malloc(N * sizeof *v);
    assert(v != NULL);
    for (int i = 0; i < N; i++)
        v[i] = i % 10;

    assert(parallel_sum(v, N, 1) == 4500000);
    assert(parallel_sum(v, N, 4) == 4500000);
    assert(parallel_sum(v, N, 7) == 4500000); // slices of different sizes
    free(v);

    pthread_t th[4];
    for (int i = 0; i < 4; i++)
        assert(pthread_create(&th[i], NULL, increment, NULL) == 0);
    for (int i = 0; i < 4; i++)
        pthread_join(th[i], NULL);
    assert(counter == 400000);
    return 0;
}
