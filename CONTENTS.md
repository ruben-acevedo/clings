# What the course teaches

clings has 66 exercises in 10 modules. This page lists, exercise by
exercise, what is taught and what you do. The explanation of each topic
is in the mini-lesson at the top of the exercise file itself.

When you finish, you will have written from scratch: a dynamic vector, a linked list,
a string builder, a hash table, a binary search tree, a
memory allocator, a multithreaded program, an interpreter for a mini
language with variables, a `grep`, a UTF-8 decoder and a pool allocator.

## Module 1: Fundamentals (01 to 11)

The basics of the language: how a C program is put together and how it decides and repeats.

| No. | Exercise | What it teaches | What you do |
|---|---|---|---|
| 01 | `hello_world` | `main`, `#include`, `printf`, semicolons, how to read a gcc error | Fix two compile errors |
| 02 | `variables` | Types (`int`, `double`, `char`), declaration, `assert` | Declare a missing variable |
| 03 | `division` | Integer and real division, casts, remainder (`%`) | Fix three calculations |
| 04 | `functions` | Function definition, prototypes, declaration order | Write prototypes and a function |
| 05 | `if_else` | Comparisons, `&&`, `\|\|`, `!`, the `=` versus `==` trap | Implement one function and fix another |
| 06 | `char_ascii` | `char` as a number, the ASCII table, arithmetic with characters | Convert lowercase to uppercase and a character to a digit |
| 07 | `switch` | `switch`, `case`, `break`, `default`, fall-through between cases | Fix a `switch` without `break` |
| 08 | `loops` | `for`, `while`, `do-while`, off-by-one errors | Fix a loop and write two (digits, primes) |
| 09 | `overflow` | Type limits, `INT_MAX`, `long long`, undefined behavior, `unsigned` | Avoid two integer overflows |
| 10 | `recursion` | Base case, recursive step, stack overflow | Recursive factorial, Fibonacci and GCD |
| 11 | `scope_static` | Local and global variables, `static`, name shadowing | Fix a counter and a hidden variable |

## Module 2: Pointers, arrays and strings (12 to 20)

The heart of C: memory addresses and everything built with them.

| No. | Exercise | What it teaches | What you do |
|---|---|---|---|
| 12 | `pointers` | Address (`&`), access to the pointed-to value (`*`), `NULL` | Point pointers and change variables through them |
| 13 | `swap` | Pass by value, pointers as parameters, output parameters | Write `swap` and a function with two results |
| 14 | `arrays` | Arrays, indexes, out-of-bounds access, AddressSanitizer | Fix an invalid access and find the largest element |
| 15 | `decay` | `sizeof`, arrays turning into pointers when passed to functions | Pass the array size as a parameter |
| 16 | `pointer_arithmetic` | `p + 1`, `v[i]` equals `*(v + i)`, pointer difference, `const` | Search a range and reverse an array with two pointers |
| 17 | `strings` | A string as an array of `char` terminated by `'\0'`, `size_t` | Write your own `strlen` |
| 18 | `string_copy` | Copying strings, room for the terminator, buffer overflow | Write the copy and fix the size of a buffer |
| 19 | `string_h` | `strlen`, `strcmp`, `strcpy`, `strcat`, `strchr`, `strstr`; why `==` does not compare strings | Use the library in three functions |
| 20 | `matrices` | Two-dimensional arrays, `#define` for constants | Sum the diagonal and fix the transpose |

## Module 3: Compound types (21 to 25)

How to create your own types to model data.

| No. | Exercise | What it teaches | What you do |
|---|---|---|---|
| 21 | `structs` | `struct`, access with `.` and `->`, copy by value | Fix access through a pointer and return a struct |
| 22 | `typedef` | `typedef`, arrays of structs, copy versus pointer | Search an array of structs and change an element |
| 23 | `enum` | `enum`, `switch` over an enum, missing-case warning | Complete a `switch` and convert an enum to text |
| 24 | `union` | `union`, tagged unions, designated initializers, comparing `double`s | Compute the area of shapes of different kinds |
| 25 | `bits` | `&`, `\|`, `^`, `~`, `<<`, `>>`, flags, `<stdint.h>`, `<stdbool.h>` | Set, clear, test and count bits |

## Module 4: Dynamic memory (26 to 32)

Memory you ask for and give back: what makes C powerful and dangerous.

| No. | Exercise | What it teaches | What you do |
|---|---|---|---|
| 26 | `malloc` | Stack versus heap, `malloc`, `free`, memory leaks | Fix a leak |
| 27 | `dangling_pointer` | Returning the address of a local variable, use after `free` | Fix both bugs |
| 28 | `strdup` | Strings on the heap, who owns the memory | Duplicate and concatenate strings into new memory |
| 29 | `realloc` | `realloc`, capacity versus length, doubling growth | Write a **dynamic vector** |
| 30 | `dynamic_matrix` | `int **`, `calloc`, order of freeing | Create and free a variable-size matrix |
| 31 | `linked_list` | Nodes, self-referencing structs, walking and freeing | Write a **linked list** |
| 32 | `pointer_to_pointer` | `**` to change the caller's pointer, removal without special cases | Append to the end and remove from any position in the list |

## Module 5: Advanced functions and the preprocessor (33 to 37)

Tools for writing flexible, reusable code.

| No. | Exercise | What it teaches | What you do |
|---|---|---|---|
| 33 | `function_pointers` | Function pointers, function `typedef`s, callbacks | Map and filter with functions passed as parameters |
| 34 | `qsort` | `qsort`, `void *`, comparators, the `x - y` trap | Sort integers and structs by two criteria |
| 35 | `void_generic` | Code that works for any type, working in bytes, `memcpy` | Write generic swap and search |
| 36 | `macros` | `#define`, macros with parameters and their dangers, `#ifdef` | Fix two macros and create one |
| 37 | `variadic` | `...`, `va_list`, `va_start`, `va_arg`, `va_end` | Sum and average with a variable number of arguments |

## Module 6: Errors and files (38 to 42)

How a real program deals with what goes wrong and with the disk.

| No. | Exercise | What it teaches | What you do |
|---|---|---|---|
| 38 | `error_codes` | Return codes, `errno`, `strtol` and its error cases | Convert text to a number, validating everything |
| 39 | `goto_cleanup` | Freeing resources on every error path, `goto out` | Fix leaks on the failure paths |
| 40 | `snprintf` | String formatting, why not to use `sprintf`, truncation | Replace unsafe formatting with a safe one |
| 41 | `text_files` | `FILE *`, `fopen`, `fprintf`, `fgets`, `fgetc`, `fscanf`, `stdin`/`stdout` | Write and read numbers in a text file |
| 42 | `binary_files` | `fwrite`, `fread`, `fseek`, fixed-size records | Save structs and change a record in the middle of the file |

## Module 7: Code organization (43 and 44)

How to split a large program into parts.

| No. | Exercise | What it teaches | What you do |
|---|---|---|---|
| 43 | `modules` | Multiple files, header (`.h`) and implementation (`.c`), include guards, `static` | Complete a stack module split across files |
| 44 | `opaque_type` | Hiding a struct's fields, creating and destroying objects, rules enforced by the module | Implement a bank account module |

## Module 8: Data structures and final project (45 to 53)

Bigger exercises, in which you put everything together to build pieces of real programs.

| No. | Exercise | What it teaches | What you do |
|---|---|---|---|
| 45 | `ring_buffer` | Queues, ring buffers, indexes with `%` | Write a **ring buffer** |
| 46 | `string_builder` | Growing text, struct invariants, `vsnprintf`, `va_copy` | Write a **string builder** with formatting |
| 47 | `hashmap` | Hash functions, buckets, collisions, copying keys | Write a string-to-int **hash table** |
| 48 | `binary_tree` | Binary search trees, recursion over trees, in-order traversal | Write insert, search, height, traversal and free |
| 49 | `arena` | Your own allocator, memory alignment, freeing everything at once | Write an **arena allocator** |
| 50 | `threads` | `pthread_create`, `pthread_join`, race conditions, mutexes | Sum an array in parallel and protect a counter |
| 51 | `tokenizer` | Lexical analysis, tokens, a cursor with a pointer to pointer, `strtod` | Turn text into tokens |
| 52 | `calculator` | Grammars, operator precedence, recursive descent parsers | Write an expression **calculator** |
| 53 | `interpreter` | Open project: variable table, assignment, errors without side effects | Write an **interpreter** with variables, with no skeleton provided |

## Module 9: C for real programs (54 to 58)

What it takes to go from functions checked by `assert` to tools you run in the terminal.

| No. | Exercise | What it teaches | What you do |
|---|---|---|---|
| 54 | `command_line_args` | `argc`, `argv`, exit codes, testing a program through a function | Parse the options of a `tail`-like program |
| 55 | `reading_lines` | Lines longer than the buffer, `fgetc`, `stdin` as a `FILE *` | Write a `read_line` that handles lines of any length |
| 56 | `signed_unsigned` | Signed/unsigned conversions, integer promotions, `1u << 31` | Fix three bugs that the compiler and UBSan point out |
| 57 | `makefile` | `make`, rules, object files, pattern rules, `$@` and `$<` | Fix a broken `Makefile` |
| 58 | `grep` | Project: options, line-by-line reading, case-insensitive search, exit codes | Write a **grep** with `-i`, `-v`, `-n` and `-c` |

## Module 10: Advanced C (59 to 66)

Techniques found in compilers, kernels, game engines and databases.

| No. | Exercise | What it teaches | What you do |
|---|---|---|---|
| 59 | `modern_c` | `static_assert`, compound literals, flexible array members, `_Generic` | Fix an assertion, build a string in one `malloc`, write a type-generic macro |
| 60 | `serialization` | Endianness, portable binary formats, strict aliasing, type punning with `memcpy` | Pack and unpack a struct byte by byte |
| 61 | `utf8` | Unicode, code points, UTF-8 encoding, rejecting invalid input | Write a **UTF-8 decoder** |
| 62 | `intrusive_list` | `offsetof`, `container_of`, circular doubly linked lists with a sentinel | Write a kernel-style intrusive list |
| 63 | `pool_allocator` | Fixed-size allocation, free lists stored inside free memory, `union` | Write a **pool allocator** |
| 64 | `atomics` | `<stdatomic.h>`, compare-and-swap, `atomic_flag`, spinlocks | Fix a race, write an atomic max and a spinlock |
| 65 | `setjmp` | `setjmp`, `longjmp`, `volatile`, error recovery in a recursive parser | Make parse errors jump straight back to the top |
| 66 | `x_macros` | `#`, `##`, X-macros | Generate an enum and its tables from a single list |

## What is left out

The course covers the C language, the standard library, POSIX threads and
`make`. It does not cover: other build systems (CMake), debuggers (gdb),
networking (sockets), system calls specific to one operating system, or
graphical interfaces.
