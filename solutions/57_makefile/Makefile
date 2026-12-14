# Builds stats_demo from main.c and stats.c.
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
OUT = stats_demo
OBJS = main.o stats.o

# Linking: the program depends on every object file.
$(OUT): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(OUT)

# Compiling: any .o comes from the .c with the same name (and is redone if the header changes).
%.o: %.c stats.h
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(OBJS) $(OUT)
