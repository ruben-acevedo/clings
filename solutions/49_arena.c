// 49 - Writing your own allocator: the arena
//
// malloc/free per object is flexible, but it is expensive and invites leaks.
// Many programs (compilers, games, servers) use ARENAS: you ask for
// ONE big block at once and the allocations are just "slices" taken from it in
// sequence. Allocating is adding to a counter. There is no individual free:
// when the work is done (a game frame, a request...), everything is
// freed at once, by resetting the counter.
//
// The technical detail is ALIGNMENT: the processor requires (or prefers) that
// a double sit at an address that is a multiple of 8, an int at a multiple of 4...
// _Alignof(type) gives that number. Before slicing, round the position
// up to the next multiple of the alignment. For powers of 2:
//   aligned = (pos + alignment - 1) & ~(alignment - 1)
// (this is why structs have "holes" between their fields.)
//
// TASK: implement the four functions.
// HINT: init: malloc(cap) into base; store cap; used = 0; return base != NULL.
// HINT: alloc: compute the aligned start from a->used. If start > cap or size > cap - start, return NULL. Otherwise used = start + size and return a->base + start.
// HINT: reset: used = 0 (the block is still there).   free: free(base) and zero the fields.
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    unsigned char *base; // the big block
    size_t cap;          // size of the block
    size_t used;         // how many bytes have already been sliced
} Arena;

// Reserves a block of cap bytes. Returns 1, or 0 if memory runs out.
int arena_init(Arena *a, size_t cap) {
    a->base = malloc(cap);
    a->cap = cap;
    a->used = 0;
    return a->base != NULL;
}

// Returns size bytes, at an address that is a multiple of alignment (a power
// of 2). Returns NULL if it does not fit.
void *arena_alloc(Arena *a, size_t size, size_t alignment) {
    size_t start = (a->used + alignment - 1) & ~(alignment - 1);
    if (start > a->cap || size > a->cap - start)
        return NULL;
    a->used = start + size;
    return a->base + start;
}

// "Frees" all the allocations at once; the arena can be reused.
void arena_reset(Arena *a) {
    a->used = 0;
}

// Gives the block back to the system.
void arena_free(Arena *a) {
    free(a->base);
    a->base = NULL;
    a->cap = 0;
    a->used = 0;
}

int main(void) {
    Arena a;
    assert(arena_init(&a, 64));

    char *c = arena_alloc(&a, 1, 1);
    double *d = arena_alloc(&a, sizeof *d, _Alignof(double));
    assert(c != NULL && d != NULL);
    assert((uintptr_t)d % _Alignof(double) == 0);
    assert((unsigned char *)d - (unsigned char *)c == (ptrdiff_t)_Alignof(double));
    *c = 'x';
    *d = 3.5;

    int *v = arena_alloc(&a, 10 * sizeof *v, _Alignof(int));
    assert(v != NULL);
    for (int i = 0; i < 10; i++)
        v[i] = i;
    assert(*c == 'x' && *d == 3.5); // nothing was stepped on

    assert(a.used == 56);
    assert(arena_alloc(&a, 16, 1) == NULL); // does not fit
    assert(arena_alloc(&a, 8, 1) != NULL);  // fits exactly
    assert(arena_alloc(&a, 1, 1) == NULL);  // full

    arena_reset(&a);
    assert(arena_alloc(&a, 1, 1) == (void *)c); // back to the start of the block

    arena_free(&a);
    assert(a.base == NULL && a.cap == 0 && a.used == 0);
    return 0;
}
