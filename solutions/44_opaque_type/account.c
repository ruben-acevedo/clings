// Implementation of the account module. Only here are the fields visible.
#include "account.h"

#include <stdlib.h>
#include <string.h>

struct Account {
    char *owner;  // copy allocated with malloc
    long balance; // in cents; never negative
};

Account *account_create(const char *owner) {
    Account *a = malloc(sizeof *a);
    if (a == NULL)
        return NULL;
    a->owner = malloc(strlen(owner) + 1);
    if (a->owner == NULL) {
        free(a);
        return NULL;
    }
    strcpy(a->owner, owner);
    a->balance = 0;
    return a;
}

void account_destroy(Account *a) {
    if (a == NULL)
        return;
    free(a->owner);
    free(a);
}

int account_deposit(Account *a, long cents) {
    if (cents <= 0)
        return 0;
    a->balance += cents;
    return 1;
}

int account_withdraw(Account *a, long cents) {
    if (cents <= 0 || cents > a->balance)
        return 0;
    a->balance -= cents;
    return 1;
}

long account_balance(const Account *a) {
    return a->balance;
}

const char *account_owner(const Account *a) {
    return a->owner;
}
