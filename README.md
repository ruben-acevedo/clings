<p align="center"><img src="assets/banners/mascot.svg" alt="clings: learn C by fixing small, broken programs. A gecko mascot catches a bug." width="100%"></p>

# clings

A C course made of exercises, in the style of [rustlings](https://github.com/rust-lang/rustlings):
small programs, broken or incomplete, for you to fix. It starts at
"Hello, world", goes through writing an interpreter for a mini language and
your own command-line tools, and ends with advanced topics such as atomics,
custom allocators and UTF-8.

Each exercise has a **mini-lesson** at the top of the file, a **task** and
**tests** (`assert`) that tell you whether you got it right. An exercise only
uses what the previous ones taught.

The full contents, exercise by exercise, are in [CONTENTS.md](CONTENTS.md).

## Installation

You need `git`, `gcc`, `make` and `bash`.

- **Linux (Debian/Ubuntu):** `sudo apt install git gcc make`
- **Windows:** install [WSL](https://learn.microsoft.com/windows/wsl/install) and follow the Linux instructions inside it.
- **macOS:** the `gcc` that ships with the system is actually clang. The course
  was only tested with real gcc on Linux; on macOS some exercises may show
  messages different from the ones described in the lessons.

Then download the course:

```sh
git clone https://github.com/ruben-acevedo/clings.git
cd clings
```

## How to use it

```sh
./clings.sh          # compiles and runs the current exercise, showing what is left
./clings.sh hint     # shows the hints for the current exercise
./clings.sh list     # shows your progress
```

The cycle is always the same:

1. Run `./clings.sh`. It shows which exercise is current and the error.
2. Open the file in `exercises/`, **read the lesson** and do the task.
3. Run it again. Repeat until you see "It compiles and passes!".
4. Delete the first line of the file (`// I AM NOT DONE`) to move on.

Do not change the `assert`s or the `main` function (unless the task asks you
to): they are the test.

## How to read the errors

- **Compile error** (`file.c:18:5: error: ...`): gcc tells you the file,
  line and column. Always fix the **first** error; the others are usually a
  consequence of it. The exercises compile with all warnings turned on and
  treated as errors: in C, a compiler warning is almost always a bug.
- **`Assertion ... failed`**: it compiled, but the result is wrong. The message
  shows the line of the test that failed.
- **`AddressSanitizer` / `LeakSanitizer` / `runtime error`**: your program
  touched memory it should not have, forgot a `free` or did an invalid
  calculation. Look in the report for the first line that mentions your file:
  that is where it happened. In C these bugs usually go unnoticed; here the
  detectors are always on so you learn not to make them.

Stuck? Use `./clings.sh hint`. Still stuck? Put `printf`s in the code to see
the values. As a last resort, there is a solution for each exercise in
`solutions/`. But really try first: struggling with it is how you learn.
After passing, it is worth comparing your solution with the one in `solutions/`.

## Roadmap

| Module | Exercises | Topic |
|---|---|---|
| 1 | 01 to 11 | Fundamentals |
| 2 | 12 to 20 | Pointers, arrays and strings |
| 3 | 21 to 25 | Compound types |
| 4 | 26 to 32 | Dynamic memory |
| 5 | 33 to 37 | Advanced functions and the preprocessor |
| 6 | 38 to 42 | Errors and files |
| 7 | 43 and 44 | Code organization |
| 8 | 45 to 53 | Data structures and final project |
| 9 | 54 to 58 | C for real programs |
| 10 | 59 to 66 | Advanced C |

The details of each exercise are in [CONTENTS.md](CONTENTS.md).

Modules 1 to 4 are the foundation: take it slow, especially with pointers (12 to
16) and memory (26 to 32). That is where C stops being "just another language".
From 45 onward the exercises are bigger: you build, from scratch, the pieces
large programs are made of. Module 9 turns that into real command-line tools,
and module 10 covers what separates intermediate from advanced C.

## For course maintainers

- An exercise is a file `exercises/NN_name.c`, or a folder
  `exercises/NN_name/` whose `.c` files are compiled together (or built with
  `make`, if the folder has a `Makefile`). The order is alphabetical.
- The hints are the lines starting with `// HINT: `.
- Every exercise has its solution, with the same name, in `solutions/`.
- `./clings.sh verify` checks that every solution passes and that every exercise
  starts out failing. Run it after any change.
