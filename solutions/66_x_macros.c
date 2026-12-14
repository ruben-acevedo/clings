// 66 - Advanced preprocessor: #, ## and X-macros
//
// Two operators work only inside macros:
//   #x       turns the argument into a string literal:  STR(hello) -> "hello"
//   a ## b   glues two tokens into one:                  GLUE(my_, var) -> my_var
//
// The "X-macro" technique uses them to keep several lists in sync. You write
// the data ONCE, as a list of calls to a macro parameter X:
//   #define COLORS(X) X(RED, 0xFF0000) X(GREEN, 0x00FF00) X(BLUE, 0x0000FF)
// and then expand it several times, each time passing a different X:
//   #define AS_ENUM(name, rgb) COLOR_##name,
//   enum Color { COLORS(AS_ENUM) };                 // COLOR_RED, COLOR_GREEN, ...
//   #define AS_STRING(name, rgb) #name,
//   const char *names[] = { COLORS(AS_STRING) };    // "RED", "GREEN", ...
// Adding a color is one line, and the enum, the table of names and the table
// of values can never get out of sync. Compilers, emulators and the Linux
// kernel use this for tables of opcodes, errors and system calls.
//
// TASK: 1) fix STR and GLUE;
//       2) from the ERRORS list, generate the enum Error (ERR_OK,
//          ERR_NOT_FOUND, ...), the error_name table ("OK", "NOT_FOUND", ...)
//          and the error_message table.
// HINT: #define STR(x) #x    and    #define GLUE(a, b) a##b
// HINT: #define AS_ENUM(name, msg) ERR_##name,   then   typedef enum { ERRORS(AS_ENUM) ERROR_COUNT } Error;  (ERROR_COUNT comes last, so it equals the number of errors)
// HINT: #define AS_NAME(name, msg) #name,   and   #define AS_MESSAGE(name, msg) msg,   expanded inside the array initializers.
#include <assert.h>
#include <string.h>

#define STR(x) #x
#define GLUE(a, b) a##b

#define ERRORS(X)                      \
    X(OK, "success")                   \
    X(NOT_FOUND, "file not found")     \
    X(NO_MEMORY, "out of memory")      \
    X(TIMEOUT, "the operation timed out")

#define AS_ENUM(name, msg) ERR_##name,
#define AS_NAME(name, msg) #name,
#define AS_MESSAGE(name, msg) msg,

typedef enum { ERRORS(AS_ENUM) ERROR_COUNT } Error;

static const char *const error_name[] = {ERRORS(AS_NAME)};
static const char *const error_message[] = {ERRORS(AS_MESSAGE)};

int main(void) {
    assert(strcmp(STR(hello), "hello") == 0);
    assert(strcmp(STR(1 + 2), "1 + 2") == 0);
    int GLUE(my_, var) = 42;
    assert(my_var == 42);

    assert(ERR_OK == 0 && ERR_TIMEOUT == 3 && ERROR_COUNT == 4);
    assert(sizeof error_name / sizeof error_name[0] == ERROR_COUNT);
    assert(sizeof error_message / sizeof error_message[0] == ERROR_COUNT);
    assert(strcmp(error_name[ERR_NOT_FOUND], "NOT_FOUND") == 0);
    assert(strcmp(error_name[ERR_TIMEOUT], "TIMEOUT") == 0);
    assert(strcmp(error_message[ERR_NO_MEMORY], "out of memory") == 0);
    return 0;
}
