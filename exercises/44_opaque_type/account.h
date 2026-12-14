// Interface of the account module. Amounts in cents.
#ifndef ACCOUNT_H
#define ACCOUNT_H

typedef struct Account Account; // opaque type: the fields live in account.c

// Creates an account with zero balance, keeping a COPY of owner.
// Returns NULL if memory runs out. Free it with account_destroy.
Account *account_create(const char *owner);

// Frees the account. Accepts NULL.
void account_destroy(Account *a);

// Deposits. Returns 1, or 0 if cents <= 0 (the balance does not change).
int account_deposit(Account *a, long cents);

// Withdraws. Returns 1, or 0 if cents <= 0 or more than the balance (the balance does not change).
int account_withdraw(Account *a, long cents);

long account_balance(const Account *a);

// The returned pointer is valid while the account exists. Do not free it.
const char *account_owner(const Account *a);

#endif
