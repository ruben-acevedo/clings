// 29 - realloc and the growing vector
//
// realloc(p, new_size) changes the size of a heap block, preserving
// its contents. Important details:
//   - the block may MOVE TO A NEW ADDRESS: always use the returned pointer;
//   - if it fails, it returns NULL and the old block is still valid. That is why
//     you never write p = realloc(p, n): on failure you lose the block.
//     Use a temporary pointer;
//   - realloc(NULL, n) works like malloc(n).
//
// With this you build the "dynamic vector", the most used data structure
// there is: an array that grows by itself. len = how many elements there are;
// cap = how many fit in the current block. When it is full, it DOUBLES the capacity
// (doubling, instead of growing one by one, keeps the average cost low).
//
// TASK: implement vector_push and vector_free.
// HINT: push: if v->len == v->cap, compute new_cap = (cap == 0 ? 4 : cap * 2), do int *p = realloc(v->data, new_cap * sizeof *p), check for NULL, update data and cap. Then: v->data[v->len++] = x;
// HINT: free: free(v->data) and set data back to NULL, len and cap to 0.
#include <assert.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t len;
    size_t cap;
} Vector;

void vector_init(Vector *v) {
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}

// Appends x to the end, growing if needed.
void vector_push(Vector *v, int x) {
    if (v->len == v->cap) {
        size_t new_cap = v->cap == 0 ? 4 : v->cap * 2;
        int *p = realloc(v->data, new_cap * sizeof *p);
        assert(p != NULL);
        v->data = p;
        v->cap = new_cap;
    }
    v->data[v->len++] = x;
}

// Frees the memory and leaves the vector empty (ready to be reused).
void vector_free(Vector *v) {
    free(v->data);
    vector_init(v);
}

int main(void) {
    Vector v;
    vector_init(&v);
    for (int i = 0; i < 1000; i++)
        vector_push(&v, i * 2);

    assert(v.len == 1000);
    assert(v.cap >= v.len);
    assert(v.data[0] == 0 && v.data[999] == 1998);

    vector_free(&v);
    assert(v.data == NULL && v.len == 0 && v.cap == 0);
    return 0;
}
