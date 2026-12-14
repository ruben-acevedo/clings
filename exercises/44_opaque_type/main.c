// I AM NOT DONE
// 44 - Opaque types (encapsulation in C)
//
// In the previous exercise, the Stack struct was in the .h: any file
// could change s.top directly and break the stack.
//
// To HIDE the fields, the header only declares that the type exists:
//   typedef struct Account Account;   // "there is a struct Account" and nothing else
// and the full definition stays inside account.c. The other files can only
// have POINTERS to Account and use them through the module's
// functions. They do not see the fields nor know the size (that is why they cannot
// create an Account on the stack: the module offers account_create and account_destroy).
//
// Gains: the rules of the type (here: balance never negative) are guaranteed
// in a single place, and the struct can change inside without breaking its users.
// This is how the standard library's FILE works.
//
// TASK: 1) this file tries to change the balance directly. That does not compile,
//          and that is exactly the idea. Replace it with a call to the right function;
//       2) implement the functions in account.c (the contract is in account.h).
// HINT: Replace the line "a->balance = 5000;" with assert(account_deposit(a, 5000));
// HINT: account_create: malloc the struct AND a copy of the name (strlen + 1). If the second allocation fails, free the first.
// HINT: account_destroy frees both things, in reverse order. Accept NULL by doing nothing.
#include <assert.h>
#include <string.h>

#include "account.h"

int main(void) {
    char name[] = "Ana";
    Account *a = account_create(name);
    assert(a != NULL);
    name[0] = 'X'; // the account kept its own copy of the name
    assert(strcmp(account_owner(a), "Ana") == 0);
    assert(account_balance(a) == 0);

    a->balance = 5000;
    assert(account_balance(a) == 5000);

    assert(!account_deposit(a, 0));
    assert(!account_deposit(a, -100));

    assert(account_withdraw(a, 1500));
    assert(account_balance(a) == 3500);
    assert(!account_withdraw(a, 4000)); // insufficient balance
    assert(!account_withdraw(a, -1));
    assert(account_balance(a) == 3500);
    assert(account_withdraw(a, 3500));
    assert(account_balance(a) == 0);

    account_destroy(a);
    account_destroy(NULL); // allowed, does nothing
    return 0;
}
