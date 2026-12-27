/* Powers modulo n, Fermat's little theorem and the Miller-Rabin test.
 * Theory: docs/theory/02-miller-rabin.md. */
#ifndef MILLER_H
#define MILLER_H

#include <stdint.h>

/* a b mod m without overflow; m >= 1. */
uint64_t mod_mul(uint64_t a, uint64_t b, uint64_t m);

/* a^e mod m by repeated squaring; m >= 1. */
uint64_t mod_pow(uint64_t a, uint64_t e, uint64_t m);

/* 1 when a^(n - 1) = 1 mod n, as for every prime n that does not divide a; n >= 2. */
int fermat_passes(uint64_t n, uint64_t a);

/* 1 when the odd number n >= 3 passes the Miller-Rabin test for the base a (0 < a mod n). */
int miller_rabin_passes(uint64_t n, uint64_t a);

/* 1 when n is prime. Exact for every 64-bit n: the bases 2, 3, 5, 7 decide below 3 215 031 751, the
 * first twelve primes above. */
int miller_rabin(uint64_t n);

/* The number of bases 1 <= a < n for which the odd number n passes the Miller-Rabin test. */
long strong_liars(long n);

/* 1 when n is a Carmichael number: composite, but a^(n - 1) = 1 mod n for every a prime to n. */
int is_carmichael(long n);

#endif
