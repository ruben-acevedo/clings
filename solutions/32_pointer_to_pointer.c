// 32 - Pointer to pointer
//
// For a function to change an int of its caller, it receives int *.
// To change a POINTER of its caller, it receives the address of the pointer:
// a pointer to pointer (struct node **).
//
// In lists this removes the special cases. "head" below is the address
// of the pointer that points to the current node: it may be the list variable in
// main, or the next field of some node. It does not matter! With
//   head = &(*head)->next;
// you move on to "the address of the next pointer". Writing to *head
// relinks the chain at that point, whether at the start, the middle or the end.
//
// TASK: 1) implement append;
//       2) implement remove_value: removes the first node with that value;
//          returns 1 if it removed one, 0 if it was not found.
// HINT: append: advance while *head != NULL; when it stops, *head is exactly the NULL pointer at the end: store the new node there.
// HINT: remove_value: when you find it ((*head)->value == value), save the node in dead, do *head = dead->next and free(dead).
#include <assert.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

void append(struct node **head, int value) {
    struct node *new_node = malloc(sizeof *new_node);
    assert(new_node != NULL);
    new_node->value = value;
    new_node->next = NULL;
    while (*head != NULL)
        head = &(*head)->next;
    *head = new_node;
}

int remove_value(struct node **head, int value) {
    for (; *head != NULL; head = &(*head)->next) {
        if ((*head)->value == value) {
            struct node *dead = *head;
            *head = dead->next;
            free(dead);
            return 1;
        }
    }
    return 0;
}

void list_free(struct node *n) {
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

int main(void) {
    struct node *l = NULL;
    for (int i = 1; i <= 4; i++)
        append(&l, i); // 1 -> 2 -> 3 -> 4
    assert(l && l->value == 1 && l->next->value == 2);
    assert(l->next->next->next->value == 4);

    assert(remove_value(&l, 1)); // the first
    assert(l->value == 2);
    assert(remove_value(&l, 3)); // one in the middle
    assert(l->value == 2 && l->next->value == 4);
    assert(remove_value(&l, 4)); // the last
    assert(l->value == 2 && l->next == NULL);
    assert(!remove_value(&l, 99));

    assert(remove_value(&l, 2));
    assert(l == NULL);
    list_free(l);
    return 0;
}
