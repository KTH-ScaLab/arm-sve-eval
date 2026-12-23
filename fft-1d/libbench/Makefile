# Compiler and flags
CC = gcc
CFLAGS = -Wall -I.. -I../include -I../../libperf
LDFLAGS = -L../libperf -lmyperf

# Source files and target
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
LIB = libbench.a

# Default target
all: $(LIB)

# Create the static library
$(LIB): $(OBJS)
	ar rcs $@ $^

# Compile object files with custom include paths
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up build artifacts
clean:
	rm -f $(OBJS) $(LIB)

