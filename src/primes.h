/* Counting primes with the sieve of Eratosthenes and the logarithmic integral.
 * Theory: docs/theory/01-prime-number-theorem.md. */
#ifndef PRIMES_H
#define PRIMES_H

#include <stdint.h>

/* The odd numbers up to limit, one bit each (bit i stands for 2i + 1, set when it is prime), and the
 * number of set bits before each 64-bit word. */
typedef struct {
    long limit;
    long words;
    uint64_t *bits;
    long *before;
} PrimeSieve;

/* Runs the sieve up to limit (at least 2). Returns 0 on success, -1 when memory runs out. */
int sieve_init(PrimeSieve *s, long limit);

/* Releases the memory of the sieve. */
void sieve_free(PrimeSieve *s);

/* 1 when n is prime, 0 otherwise; 0 <= n <= limit. */
int is_prime(const PrimeSieve *s, long n);

/* The smallest prime larger than n, or -1 when there is none up to the limit. */
long next_prime(const PrimeSieve *s, long n);

/* pi(x), the number of primes p <= x; 0 <= x <= limit. */
long prime_count(const PrimeSieve *s, long x);

/* li(x) for x > 1 by Ramanujan's series. */
double logarithmic_integral(double x);

#endif
