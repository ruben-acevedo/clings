// 31 - Linked list
//
// A linked list is a chain of "nodes" scattered across the heap. Each node
// stores a value and a pointer to the next one; the last one points to NULL.
// The whole list is represented by the pointer to the first node (the
// "head"); an empty list is NULL.
// Notice that the struct refers to itself: struct node *next.
// Compared to an array: inserting at the front is instant, but there is no
// direct access to the i-th element: you have to walk.
//
// TASK: implement push, length and list_free.
// HINT: push: allocate a node, store the value, point new_node->next to the old head and return the new one.
// HINT: length: walk with for (; n != NULL; n = n->next) counting.
// HINT: list_free: save n->next BEFORE calling free(n), otherwise you lose the rest of the list.
#include <assert.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

// Inserts value at the front of the list and returns the new head.
struct node *push(struct node *head, int value) {
    struct node *new_node = malloc(sizeof *new_node);
    assert(new_node != NULL);
    new_node->value = value;
    new_node->next = head;
    return new_node;
}

int length(const struct node *n) {
    int total = 0;
    for (; n != NULL; n = n->next)
        total++;
    return total;
}

// Frees all the nodes.
void list_free(struct node *n) {
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

int main(void) {
    struct node *l = NULL;
    assert(length(l) == 0);

    for (int i = 1; i <= 3; i++)
        l = push(l, i);

    assert(length(l) == 3);
    assert(l && l->value == 3 && l->next->value == 2 && l->next->next->value == 1);
    assert(l->next->next->next == NULL);
    list_free(l);
    return 0;
}
