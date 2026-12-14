// 22 - typedef and arrays of structs
//
// typedef gives a nickname to a type. It is widely used to avoid repeating "struct":
//   typedef struct { char name[32]; int age; } Person;
//   Person p = {"Ana", 31};
// Structs can contain arrays (like name above) and can form arrays.
//
// Remember: passing a struct to a function passes a COPY. For the function
// to change the original (or just to avoid copying a large struct), pass a pointer.
//
// TASK: 1) implement oldest: returns a pointer to the person with the
//          highest age, or NULL if n == 0;
//       2) fix birthday: right now it changes only a copy
//          (change the call in main too).
// HINT: oldest: keep a pointer to the best so far (start at &ps[0]) and compare the ages.
// HINT: void birthday(Person *p) { p->age++; } and call it with &people[2].
#include <assert.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    char name[32];
    int age;
} Person;

const Person *oldest(const Person *ps, int n) {
    if (n == 0)
        return NULL;
    const Person *best = &ps[0];
    for (int i = 1; i < n; i++)
        if (ps[i].age > best->age)
            best = &ps[i];
    return best;
}

void birthday(Person *p) {
    p->age++;
}

int main(void) {
    Person people[] = {{"Ana", 31}, {"Bruno", 47}, {"Carla", 25}};

    const Person *v = oldest(people, 3);
    assert(v != NULL && strcmp(v->name, "Bruno") == 0);
    assert(oldest(people, 0) == NULL);

    birthday(&people[2]);
    assert(people[2].age == 26);
    return 0;
}
