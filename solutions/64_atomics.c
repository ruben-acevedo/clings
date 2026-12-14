// 64 - Atomics: sharing data without a mutex
//
// A mutex (50) works, but every lock and unlock has a cost. For simple
// operations on a single variable, the processor offers ATOMIC instructions,
// which read, change and write in one indivisible step. C11 exposes them in
// <stdatomic.h>:
//   atomic_long n = 0;          // an atomic variable (n++ on it is atomic too)
//   atomic_fetch_add(&n, 1);    // n += 1 atomically; returns the OLD value
//   atomic_load(&n);  atomic_store(&n, 5);
//   atomic_compare_exchange_weak(&n, &expected, desired)
//       "if n still equals expected, set it to desired and return true;
//        otherwise copy n's current value into expected and return false".
// That last one, "compare-and-swap" (CAS), is the building block of lock-free
// algorithms: read, compute the new value, try to publish it with CAS, and
// retry if another thread changed the variable in the meantime.
//
// atomic_flag is the simplest atomic type: a boolean with test-and-set. It is
// the basis of a SPINLOCK, a lock that, instead of putting the thread to sleep,
// keeps trying in a loop. Good when the lock is held for a very short time.
//
// Careful: a data race does not fail every time. The plain counter below may
// even give the right total on some runs, which is exactly why races are so
// dangerous.
//
// TASK: 1) make the hits counter atomic, so no increment is lost;
//       2) implement atomic_max with a CAS loop;
//       3) implement spin_lock and spin_unlock with atomic_flag.
// HINT: Declare hits as atomic_long and increment it with atomic_fetch_add(&hits, 1) (or hits++, which is atomic on an atomic type).
// HINT: atomic_max: int cur = atomic_load(m); while (cur < value && !atomic_compare_exchange_weak(m, &cur, value)) ; (a failed CAS refreshes cur).
// HINT: spin_lock: while (atomic_flag_test_and_set(f)) ;   spin_unlock: atomic_flag_clear(f);
#include <assert.h>
#include <pthread.h>
#include <stdatomic.h>

enum { THREADS = 4, ROUNDS = 50000 };

// ---- part 1: a counter shared by all threads ----

static atomic_long hits = 0;

void *count_hits(void *arg) {
    (void)arg;
    for (int i = 0; i < ROUNDS; i++)
        atomic_fetch_add(&hits, 1);
    return NULL;
}

// ---- part 2: compare-and-swap ----

// Sets *m to the larger of *m and value, even with many threads calling it at once.
void atomic_max(atomic_int *m, int value) {
    int cur = atomic_load(m);
    while (cur < value && !atomic_compare_exchange_weak(m, &cur, value))
        ; // another thread changed *m: cur now holds its new value, try again
}

// ---- part 3: a spinlock ----

void spin_lock(atomic_flag *f) {
    while (atomic_flag_test_and_set(f))
        ; // someone else holds it: keep trying
}

void spin_unlock(atomic_flag *f) {
    atomic_flag_clear(f);
}

static atomic_flag lock = ATOMIC_FLAG_INIT;
static long plain_counter = 0; // a NORMAL variable, protected by the spinlock
static atomic_int biggest = 0;

void *worker(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < ROUNDS; i++) {
        spin_lock(&lock);
        plain_counter++;
        spin_unlock(&lock);
        atomic_max(&biggest, id * ROUNDS + i);
    }
    return NULL;
}

int main(void) {
    pthread_t th[THREADS];
    for (int i = 0; i < THREADS; i++)
        assert(pthread_create(&th[i], NULL, count_hits, NULL) == 0);
    for (int i = 0; i < THREADS; i++)
        pthread_join(th[i], NULL);
    assert(hits == (long)THREADS * ROUNDS);

    atomic_int m = 5;
    atomic_max(&m, 3);
    assert(atomic_load(&m) == 5);
    atomic_max(&m, 9);
    assert(atomic_load(&m) == 9);

    int ids[THREADS];
    for (int i = 0; i < THREADS; i++) {
        ids[i] = i;
        assert(pthread_create(&th[i], NULL, worker, &ids[i]) == 0);
    }
    for (int i = 0; i < THREADS; i++)
        pthread_join(th[i], NULL);
    assert(plain_counter == (long)THREADS * ROUNDS);
    assert(atomic_load(&biggest) == THREADS * ROUNDS - 1);
    return 0;
}
