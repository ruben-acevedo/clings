// Implementation of the account module. Only here are the fields visible.
#include "account.h"

#include <stdlib.h>
#include <string.h>

struct Account {
    char *owner;  // copy allocated with malloc
    long balance; // in cents; never negative
};

Account *account_create(const char *owner) {
    (void)owner;
    return NULL;
}

void account_destroy(Account *a) {
    (void)a;
}

int account_deposit(Account *a, long cents) {
    (void)a;
    (void)cents;
    return 0;
}

int account_withdraw(Account *a, long cents) {
    (void)a;
    (void)cents;
    return 0;
}

long account_balance(const Account *a) {
    (void)a;
    return 0;
}

const char *account_owner(const Account *a) {
    (void)a;
    return "";
}
