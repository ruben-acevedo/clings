// 45 - Ring buffer
//
// From here on you build complete data structures, putting together
// what you have learned. They are the pieces large programs are made of.
//
// QUEUE: the first one in is the first one out (like a line at the bank).
// The "circular queue" (ring buffer) uses a fixed array without ever shifting the
// elements: it keeps the index of the first one (head) and the count (len).
//   - the next free slot is at (head + len) % CAP;
//   - when taking one out, head advances: head = (head + 1) % CAP.
// The % CAP makes the indexes "wrap around" when they reach the end of the array.
// It is used in every kind of buffer: keyboard, audio, network, logs...
//
// TASK: implement queue_put and queue_take.
// HINT: put: if q->len == CAP return 0; store at q->data[(q->head + q->len) % CAP] and add 1 to len.
// HINT: take: if q->len == 0 return 0; *x = q->data[q->head]; advance head with % CAP and decrease len.
#include <assert.h>

enum { CAP = 4 };

typedef struct {
    int data[CAP];
    int head; // index of the oldest element
    int len;  // how many elements there are
} Queue;

// Puts x at the end of the queue. Returns 1, or 0 if it is full.
int queue_put(Queue *q, int x) {
    if (q->len == CAP)
        return 0;
    q->data[(q->head + q->len) % CAP] = x;
    q->len++;
    return 1;
}

// Takes out the oldest element and stores it in *x. Returns 1, or 0 if it is empty.
int queue_take(Queue *q, int *x) {
    if (q->len == 0)
        return 0;
    *x = q->data[q->head];
    q->head = (q->head + 1) % CAP;
    q->len--;
    return 1;
}

int main(void) {
    Queue q = {0};
    int x = 0;
    assert(!queue_take(&q, &x));

    for (int i = 1; i <= CAP; i++)
        assert(queue_put(&q, i));
    assert(!queue_put(&q, 99)); // full

    assert(queue_take(&q, &x) && x == 1);
    assert(queue_take(&q, &x) && x == 2);
    assert(queue_put(&q, 5) && queue_put(&q, 6)); // here the indexes wrap around
    for (int i = 3; i <= 6; i++)
        assert(queue_take(&q, &x) && x == i);
    assert(q.len == 0);

    for (int i = 0; i < 1000; i++) {
        assert(queue_put(&q, i));
        assert(queue_take(&q, &x) && x == i);
    }
    return 0;
}
