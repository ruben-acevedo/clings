// 42 - Binary files
//
// Instead of text, you can write the bytes of memory directly:
//   fwrite(pointer, size_of_each, count, f)   returns how many items it wrote
//   fread(pointer, size_of_each, count, f)    returns how many items it read
// It is fast and compact, and since every record has the same size you can
// jump straight to the i-th one:
//   fseek(f, i * sizeof(Account), SEEK_SET);   // position from the start
// (SEEK_CUR = from the current position; SEEK_END = from the end.)
// It is the idea behind every database.
//
// Careful in real life: this format depends on the machine and the compiler
// (byte order, alignment padding inside the struct). To exchange
// data between different machines, you define an explicit format.
//
// TASK: 1) save: writes n accounts; returns how many it wrote;
//       2) load: reads up to max accounts; returns how many it read;
//       3) update_balance: changes the balance of the account at index i directly in the
//          file, without rewriting the others. Returns 0, or -1 on failure.
// HINT: save: return (int)fwrite(as, sizeof *as, n, f);   load is the same, with fread.
// HINT: update: fseek to account i, fread ONE account, change the balance, fseek again to the same place (the read moved the position!) and fwrite. Check the return value of each step.
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    double balance;
    char name[20];
} Account;

int save(FILE *f, const Account *as, int n) {
    return (int)fwrite(as, sizeof *as, n, f);
}

int load(FILE *f, Account *as, int max) {
    return (int)fread(as, sizeof *as, max, f);
}

int update_balance(FILE *f, int i, double new_balance) {
    long pos = (long)i * (long)sizeof(Account);
    Account a;
    if (fseek(f, pos, SEEK_SET) != 0 || fread(&a, sizeof a, 1, f) != 1)
        return -1;
    a.balance = new_balance;
    if (fseek(f, pos, SEEK_SET) != 0 || fwrite(&a, sizeof a, 1, f) != 1)
        return -1;
    return 0;
}

int main(void) {
    Account accounts[3] = {{1, 100.0, "Ana"}, {2, 250.5, "Bruno"}, {3, 0.0, "Carla"}};

    FILE *f = tmpfile();
    assert(f != NULL);
    assert(save(f, accounts, 3) == 3);

    assert(update_balance(f, 1, 999.0) == 0);
    assert(update_balance(f, 7, 1.0) == -1); // account 7 does not exist

    rewind(f);
    Account loaded[8];
    assert(load(f, loaded, 8) == 3);
    assert(loaded[0].id == 1 && loaded[0].balance == 100.0);
    assert(loaded[1].id == 2 && loaded[1].balance == 999.0);
    assert(strcmp(loaded[1].name, "Bruno") == 0);
    assert(loaded[2].id == 3 && strcmp(loaded[2].name, "Carla") == 0);

    fclose(f);
    return 0;
}
