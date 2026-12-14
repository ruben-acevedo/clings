// 62 - Intrusive lists and container_of
//
// In exercise 31 the list node CONTAINED the value. Large C code bases (the
// Linux kernel, game engines, databases) often do the opposite: the object
// contains the node. A struct that needs to be in a list embeds a link field,
// and the list code only knows about links:
//   struct task { int id; struct link by_order; struct link by_urgent; };
// Advantages: no separate allocation per node, one object can be in several
// lists at once (one link field for each), and the list code is generic.
//
// The trick is getting from the link back to the object around it.
// offsetof(type, field) (<stddef.h>) is the distance in bytes from the start
// of the struct to the field. Subtract it from the field's address:
//   #define container_of(ptr, type, field) ((type *)((char *)(ptr) - offsetof(type, field)))
//
// This list is also CIRCULAR and DOUBLY linked, with a "sentinel" head: an
// empty list is a head that points to itself. Inserting and removing never
// run into NULL, so there are no special cases at all (compare with 32).
//
// TASK: implement container_of, list_insert_after, list_remove and sum_ids.
// HINT: container_of: exactly the macro shown in the lesson.
// HINT: list_insert_after(pos, n): n->prev = pos; n->next = pos->next; pos->next->prev = n; pos->next = n;
// HINT: list_remove(n): n->prev->next = n->next; n->next->prev = n->prev; then list_init(n), so it points to itself ("in no list").
// HINT: sum_ids: for (struct link *l = head->next; l != head; l = l->next) total += container_of(l, struct task, by_order)->id;
#include <assert.h>
#include <stddef.h>

struct link {
    struct link *prev, *next;
};

#define container_of(ptr, type, field) \
    ((type *)((char *)(ptr) - offsetof(type, field)))

// An empty list: the head points to itself.
void list_init(struct link *head) {
    head->prev = head->next = head;
}

int list_empty(const struct link *head) {
    return head->next == head;
}

// Inserts n right after pos (if pos is the head, n becomes the first element).
void list_insert_after(struct link *pos, struct link *n) {
    n->prev = pos;
    n->next = pos->next;
    pos->next->prev = n;
    pos->next = n;
}

// Takes n out of the list it is in.
void list_remove(struct link *n) {
    n->prev->next = n->next;
    n->next->prev = n->prev;
    list_init(n);
}

struct task {
    int id;
    struct link by_order;  // position in the list of all tasks
    struct link by_urgent; // position in the list of urgent tasks
};

// Sum of the ids of the tasks in a list linked through their by_order field.
int sum_ids(struct link *head) {
    int total = 0;
    for (struct link *l = head->next; l != head; l = l->next)
        total += container_of(l, struct task, by_order)->id;
    return total;
}

int main(void) {
    struct task t[4] = {{.id = 1}, {.id = 2}, {.id = 3}, {.id = 4}};
    struct link all, urgent;
    list_init(&all);
    list_init(&urgent);
    assert(list_empty(&all) && sum_ids(&all) == 0);

    for (int i = 3; i >= 0; i--)
        list_insert_after(&all, &t[i].by_order); // each one goes to the front: 1, 2, 3, 4
    assert(sum_ids(&all) == 10);
    assert(container_of(all.next, struct task, by_order) == &t[0]);
    assert(container_of(all.prev, struct task, by_order) == &t[3]); // circular: the last is right before the head

    list_insert_after(&urgent, &t[2].by_urgent); // task 3 is now in BOTH lists
    assert(container_of(urgent.next, struct task, by_urgent)->id == 3);

    list_remove(&t[1].by_order);
    assert(sum_ids(&all) == 8);
    list_remove(&t[2].by_order); // task 3 leaves the list of all tasks...
    assert(sum_ids(&all) == 5);
    assert(!list_empty(&urgent)); // ...but is still urgent
    list_remove(&t[0].by_order);
    list_remove(&t[3].by_order);
    assert(list_empty(&all));
    return 0;
}
