// I AM NOT DONE
// 57 - Building with make
//
// Typing the gcc command by hand stops scaling once a program has many files.
// The standard tool is make, which reads a file called Makefile made of RULES:
//   target: dependencies
//   <TAB>command
// meaning "to produce target, run command; redo it only if some dependency is
// newer than the target". So after you edit one .c, make recompiles only that
// file and links again: on large projects, the difference between seconds and hours.
//
// The usual layout: each .c becomes a .o (an "object file": compiled, not yet
// linked) with gcc -c, and a final step links all the .o files together.
// Variables (CC, CFLAGS, OBJS...) avoid repetition, and the pattern rule
//   %.o: %.c
// says how to make ANY .o from the .c with the same name. Inside a command,
// $@ is the target and $< is the first dependency.
//
// Command lines MUST start with a TAB character, not spaces. It is make's most
// famous gotcha, and the error message is "missing separator".
//
// clings runs: make -B OUT=<binary> CFLAGS=<its flags>, i.e. it forces a full
// rebuild (-B) and picks the output name and the flags. Run "make" yourself in
// this folder to experiment, and "make clean" to delete what it built.
//
// TASK: fix the Makefile in this folder (it has two bugs). The C code is fine.
// HINT: "missing separator": the command line under the %.o rule is indented with spaces. Replace them with one TAB.
// HINT: "undefined reference to `mean'": that function is in stats.c, but stats.o is not in OBJS, so it is never compiled nor linked.
#include <assert.h>

#include "stats.h"

int main(void) {
    int v[] = {4, 8, 15, 16, 23, 42};
    assert(mean(v, 6) == 18.0);
    assert(maximum(v, 6) == 42);
    return 0;
}
