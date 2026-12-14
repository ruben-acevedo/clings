// 63 - Pool allocator and free lists
//
// The arena (49) frees everything at once. Sometimes objects must be freed one
// by one, but they all have the SAME size (tree nodes, particles in a game,
// connections in a server). A POOL handles that in constant time, with no
// searching and no fragmentation:
//   - one big block is cut into slots of the same size;
//   - the FREE slots form a linked list, the "free list";
//   - alloc takes the first slot of the free list; free puts it back in front.
// The clever part: the free list costs no extra memory. A free slot holds
// nothing useful, so its "next" pointer is stored INSIDE the slot itself. A
// union says exactly that: a slot is either user data or a link.
//
// malloc itself works roughly like this inside, with one pool per size class.
//
// TASK: implement pool_init, pool_alloc and pool_free.
// HINT: pool_init: malloc(count * sizeof *p->slots); chain each slot to the next (p->slots[i].next = &p->slots[i + 1]), the last one to NULL; free_list = &p->slots[0]; used = 0.
// HINT: pool_alloc: take Slot *s = p->free_list; if it is NULL return NULL; otherwise free_list = s->next, used++, and return &s->data.
// HINT: pool_free: ignore NULL; Slot *s = (Slot *)ptr (data is the first member of the union, so they share the address); s->next = free_list; free_list = s; used--.
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct {
    double x, y, vx, vy; // a particle: what the pool hands out
} Particle;

typedef union Slot {
    Particle data;    // while allocated
    union Slot *next; // while free: the link of the free list
} Slot;

typedef struct {
    Slot *slots;     // the big block
    Slot *free_list; // first free slot, or NULL when all are in use
    size_t count;    // number of slots
    size_t used;     // how many are allocated
} Pool;

// Creates a pool with count (>= 1) slots, all free. Returns 1, or 0 if memory runs out.
int pool_init(Pool *p, size_t count) {
    p->slots = malloc(count * sizeof *p->slots);
    if (p->slots == NULL)
        return 0;
    for (size_t i = 0; i + 1 < count; i++)
        p->slots[i].next = &p->slots[i + 1];
    p->slots[count - 1].next = NULL;
    p->free_list = &p->slots[0];
    p->count = count;
    p->used = 0;
    return 1;
}

// Returns a free slot, or NULL if all are in use.
Particle *pool_alloc(Pool *p) {
    Slot *s = p->free_list;
    if (s == NULL)
        return NULL;
    p->free_list = s->next;
    p->used++;
    return &s->data;
}

// Gives a particle back to the pool. Accepts NULL.
void pool_free(Pool *p, Particle *ptr) {
    if (ptr == NULL)
        return;
    Slot *s = (Slot *)ptr;
    s->next = p->free_list;
    p->free_list = s;
    p->used--;
}

// Gives the whole block back to the system.
void pool_destroy(Pool *p) {
    free(p->slots);
    p->slots = p->free_list = NULL;
    p->count = p->used = 0;
}

int main(void) {
    Pool p;
    assert(pool_init(&p, 3));
    assert(p.count == 3 && p.used == 0);

    Particle *a = pool_alloc(&p), *b = pool_alloc(&p), *c = pool_alloc(&p);
    assert(a != NULL && b != NULL && c != NULL);
    assert(a != b && b != c && a != c);
    assert(pool_alloc(&p) == NULL); // all 3 in use
    assert(p.used == 3);
    a->x = 1;
    b->x = 2;
    c->x = 3;

    pool_free(&p, b);
    assert(p.used == 2);
    Particle *d = pool_alloc(&p);
    assert(d == b);                 // the slot freed last is reused first
    assert(a->x == 1 && c->x == 3); // the others were not touched

    pool_free(&p, a);
    pool_free(&p, c);
    pool_free(&p, d);
    pool_free(&p, NULL);
    assert(p.used == 0);

    for (int round = 0; round < 1000; round++) { // no growth: always the same 3 slots
        Particle *x = pool_alloc(&p);
        assert(x == &p.slots[0].data || x == &p.slots[1].data || x == &p.slots[2].data);
        pool_free(&p, x);
    }
    pool_destroy(&p);
    return 0;
}
