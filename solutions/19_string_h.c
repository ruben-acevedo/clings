// 19 - The <string.h> library
//
// In practice we use the ready-made functions:
//   strlen(s)        length (not counting the '\0')
//   strcmp(a, b)     compares: returns 0 if EQUAL, <0 if a comes first, >0 if after
//   strcpy(d, s)     copies s to d (d must have room!)
//   strcat(d, s)     appends s to the end of d (same)
//   strchr(s, c)     pointer to the first occurrence of the character c, or NULL
//   strstr(s, sub)   pointer to the first occurrence of sub, or NULL
//
// Trap: a == b between strings compares ADDRESSES, not the contents.
// Two equal strings in different places in memory give false.
//
// TASK: 1) fix is_admin;
//       2) implement format_name: writes "Last, First" to dest;
//       3) implement ends_with: 1 if s ends with suffix.
// HINT: is_admin: strcmp(user, "admin") == 0
// HINT: format_name: strcpy the last name, then strcat ", " and the first name.
// HINT: ends_with: if the suffix is longer than s, it does not. Otherwise compare the suffix with s + strlen(s) - strlen(suffix).
#include <assert.h>
#include <string.h>

int is_admin(const char *user) {
    return strcmp(user, "admin") == 0;
}

// dest has enough room.
void format_name(char *dest, const char *first, const char *last) {
    strcpy(dest, last);
    strcat(dest, ", ");
    strcat(dest, first);
}

int ends_with(const char *s, const char *suffix) {
    size_t n = strlen(s), m = strlen(suffix);
    return m <= n && strcmp(s + n - m, suffix) == 0;
}

int main(void) {
    char user[] = "admin"; // a copy, at another address
    assert(is_admin(user));
    assert(!is_admin("root"));

    char buf[64];
    format_name(buf, "Ada", "Lovelace");
    assert(strcmp(buf, "Lovelace, Ada") == 0);

    assert(ends_with("photo.png", ".png"));
    assert(!ends_with("photo.png", ".jpg"));
    assert(!ends_with("a", ".png"));
    return 0;
}
