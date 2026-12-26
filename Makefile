CC      ?= cc
CFLAGS  ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror
LDLIBS  += -lm
PYTHON  ?= python3

MODEL   := src/primes.c
HEADERS := src/primes.h

.PHONY: all test check clean
all: test_primes

test_primes: $(MODEL) tests/test_primes.c $(HEADERS) tests/check.h
	$(CC) $(CFLAGS) -o $@ $(MODEL) tests/test_primes.c $(LDLIBS)

# Unit tests of the models against theory.
test: test_primes
	./test_primes

# Build and tests.
check: all test

clean:
	rm -f test_primes theory_figs
