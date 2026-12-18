CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Werror

.PHONY: all clean

all: goertzel-test

goertzel-test: goertzel-test.c goertzel.c goertzel.h
	$(CC) $(CFLAGS) -I. goertzel-test.c goertzel.c -o $@

clean:
	rm -f goertzel-test
