// 47 - Hash table (dictionary)
//
// How do you find the value of a key (a text) without walking through everything? A
// HASH FUNCTION turns the key into a number; the remainder of dividing that
// number by the total number of "buckets" says which bucket it lives in:
//   index = hash(key) % BUCKETS
// Different keys may land in the same bucket (a collision), so each bucket
// is a linked list of key/value pairs. Lookup, insertion and removal look
// at only ONE bucket, which is why they are fast even with millions of items. It is the
// structure behind the dictionaries/objects/maps of every language.
// (A real table increases the number of buckets when it fills up; here it
// is fixed and small on purpose, to force collisions in the test.)
//
// The table keeps a COPY of each key: the caller may free or
// change their string whenever they want.
//
// TASK: implement map_put, map_get, map_remove and map_free.
// HINT: In all of them, start by finding the bucket: m->buckets[hash(key) % BUCKETS], and walk the list comparing with strcmp.
// HINT: put: if the key already exists, just replace the value. Otherwise create a Pair (with a copy of the key: malloc + strcpy), put it at the front of the bucket's list and add 1 to m->len.
// HINT: remove: use the pointer-to-pointer technique from exercise 32 (Pair **p = &m->buckets[i]). Free the key AND the pair.
// HINT: free: for each bucket, walk it freeing key and pair (save next first); zero the bucket and len.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { BUCKETS = 16 };

typedef struct Pair {
    char *key;
    int value;
    struct Pair *next;
} Pair;

typedef struct {
    Pair *buckets[BUCKETS];
    size_t len; // how many keys there are
} Map;

// "djb2" hash: simple and spreads short texts well.
unsigned long hash(const char *s) {
    unsigned long h = 5381;
    for (; *s != '\0'; s++)
        h = h * 33 + (unsigned char)*s;
    return h;
}

void map_init(Map *m) {
    memset(m, 0, sizeof *m); // all buckets NULL, len 0
}

// Inserts the key or updates the value if it already exists. Returns 1, or 0 if memory runs out.
int map_put(Map *m, const char *key, int value) {
    Pair **bucket = &m->buckets[hash(key) % BUCKETS];
    for (Pair *p = *bucket; p != NULL; p = p->next) {
        if (strcmp(p->key, key) == 0) {
            p->value = value;
            return 1;
        }
    }
    Pair *new_pair = malloc(sizeof *new_pair);
    if (new_pair == NULL)
        return 0;
    new_pair->key = malloc(strlen(key) + 1);
    if (new_pair->key == NULL) {
        free(new_pair);
        return 0;
    }
    strcpy(new_pair->key, key);
    new_pair->value = value;
    new_pair->next = *bucket;
    *bucket = new_pair;
    m->len++;
    return 1;
}

// If the key exists, stores the value in *value and returns 1. Otherwise returns 0.
int map_get(const Map *m, const char *key, int *value) {
    for (const Pair *p = m->buckets[hash(key) % BUCKETS]; p != NULL; p = p->next) {
        if (strcmp(p->key, key) == 0) {
            *value = p->value;
            return 1;
        }
    }
    return 0;
}

// Removes the key. Returns 1 if it removed it, 0 if it did not exist.
int map_remove(Map *m, const char *key) {
    for (Pair **p = &m->buckets[hash(key) % BUCKETS]; *p != NULL; p = &(*p)->next) {
        if (strcmp((*p)->key, key) == 0) {
            Pair *dead = *p;
            *p = dead->next;
            free(dead->key);
            free(dead);
            m->len--;
            return 1;
        }
    }
    return 0;
}

// Frees everything and leaves the map empty.
void map_free(Map *m) {
    for (int i = 0; i < BUCKETS; i++) {
        Pair *p = m->buckets[i];
        while (p != NULL) {
            Pair *next = p->next;
            free(p->key);
            free(p);
            p = next;
        }
    }
    map_init(m);
}

int main(void) {
    Map m;
    map_init(&m);
    int v = 0;

    assert(!map_get(&m, "nothing", &v));

    char key[16];
    for (int i = 0; i < 200; i++) {
        snprintf(key, sizeof key, "k%d", i);
        assert(map_put(&m, key, i * i)); // "key" is reused: the map has to copy it
    }
    assert(m.len == 200);

    for (int i = 0; i < 200; i++) {
        snprintf(key, sizeof key, "k%d", i);
        assert(map_get(&m, key, &v) && v == i * i);
    }

    assert(map_put(&m, "k7", -1)); // updates, does not duplicate
    assert(m.len == 200);
    assert(map_get(&m, "k7", &v) && v == -1);

    for (int i = 0; i < 200; i += 2) {
        snprintf(key, sizeof key, "k%d", i);
        assert(map_remove(&m, key));
    }
    assert(!map_remove(&m, "k0")); // already gone
    assert(m.len == 100);
    assert(!map_get(&m, "k10", &v));
    assert(map_get(&m, "k11", &v) && v == 121);

    map_free(&m);
    assert(m.len == 0);
    assert(!map_get(&m, "k11", &v));
    return 0;
}
