/* Quadratic reciprocity against theory: docs/theory/04-reciprocity.md (S10-S12). The squares are
 * listed by squaring, and the law is tested on symbols that are computed without it. */
#include "../src/primes.h"
#include "../src/reciprocity.h"
#include "check.h"

#include <string.h>

#define LIMIT 10000L

static PrimeSieve sieve;
static char square[LIMIT];

/* Marks the squares of the numbers prime to n; returns how many there are. */
static long mark_squares(long n)
{
    long count = 0;
    memset(square, 0, sizeof square);
    for (long x = 1; x < n; x++) {
        long a = x, b = n;
        while (b) {
            long t = a % b;
            a = b;
            b = t;
        }
        if (a == 1 && !square[x * x % n]) {
            square[x * x % n] = 1;
            count++;
        }
    }
    return count;
}

/* S10: Euler's criterion against the list of squares, for every a below every odd prime p < 1000. */
static void test_euler_criterion(void)
{
    long wrong = 0, symbols = 0;
    for (long p = 3; p < 1000; p = next_prime(&sieve, p)) {
        wrong += mark_squares(p) != (p - 1) / 2;
        for (long a = 0; a < p; a++) {
            int want = a == 0 ? 0 : square[a] ? 1 : -1;
            wrong += legendre((uint64_t)a, (uint64_t)p) != want;
            symbols++;
        }
    }
    printf("  %ld symbols, %ld wrong\n", symbols, wrong);
    CHECK(wrong == 0);
}

/* S11: (p / q)(q / p) = (-1)^((p-1)/2 (q-1)/2) for all pairs of odd primes below 10^4. */
static void test_law_of_quadratic_reciprocity(void)
{
    long pairs = 0, held = 0, opposite = 0;
    for (long p = 3; p > 0 && p < LIMIT; p = next_prime(&sieve, p)) {
        for (long q = next_prime(&sieve, p); q > 0 && q < LIMIT; q = next_prime(&sieve, q)) {
            int sign = p % 4 == 3 && q % 4 == 3 ? -1 : 1;
            pairs++;
            opposite += sign < 0;
            held += legendre((uint64_t)p, (uint64_t)q) * legendre((uint64_t)q, (uint64_t)p) == sign;
        }
    }
    printf("  %ld pairs, %ld with opposite symbols, the law holds for %ld\n", pairs, opposite, held);
    CHECK(pairs == 1228 * 1227 / 2);
    CHECK(held == pairs);
}

/* S11: the symbols of -1 and 2 for every odd prime below 10^4. */
static void test_supplementary_laws(void)
{
    long wrong = 0;
    for (long p = 3; p > 0 && p < LIMIT; p = next_prime(&sieve, p)) {
        wrong += legendre((uint64_t)(p - 1), (uint64_t)p) != (p % 4 == 1 ? 1 : -1);
        wrong += legendre(2, (uint64_t)p) != (p % 8 == 1 || p % 8 == 7 ? 1 : -1);
    }
    CHECK(wrong == 0);
}

/* S12: the Jacobi symbol against the product of Legendre symbols over the prime factors. */
static void test_jacobi_symbol(void)
{
    long wrong = 0, symbols = 0;
    for (long n = 1; n < 1000; n += 2) {
        for (long a = 0; a < 2 * n; a++) {
            int want = 1;
            long rest = n;
            for (long p = 3; rest > 1; p += 2) {
                while (rest % p == 0) {
                    want *= legendre((uint64_t)a, (uint64_t)p);
                    rest /= p;
                }
            }
            wrong += jacobi((uint64_t)a, (uint64_t)n) != want;
            symbols++;
        }
    }
    printf("  %ld symbols, %ld wrong\n", symbols, wrong);
    CHECK(wrong == 0);
}

/* S12: phi(n) / 2^r of the residues are squares, but the symbol is 1 for half of them. */
static void test_symbol_one_does_not_mean_square(void)
{
    long wrong = 0, tried = 0;
    for (long n = 3; n < 1000; n += 2) {
        long rest = n, phi = n, factors = 0, ones = 0, squares = mark_squares(n), root = 1;
        for (long p = 3; rest > 1; p += 2) {
            if (rest % p == 0) {
                phi -= phi / p;
                factors++;
                while (rest % p == 0) {
                    rest /= p;
                }
            }
        }
        while (root * root < n) {
            root++;
        }
        for (long a = 1; a < n; a++) {
            int s = jacobi((uint64_t)a, (uint64_t)n);
            ones += s == 1;
            wrong += square[a] && s != 1;
        }
        wrong += squares != phi >> factors || ones != (root * root == n ? phi : phi / 2);
        tried++;
    }
    printf("  %ld odd numbers\n", tried);
    CHECK(wrong == 0);
}

/* S12: 64-bit numbers, against Euler's criterion for the largest prime below 2^64. */
static void test_large_numbers(void)
{
    const uint64_t p = 18446744073709551557u;
    long equal = 0, squares = 0;
    for (uint64_t k = 1; k <= 20000; k++) {
        uint64_t a = k * 0x9e3779b97f4a7c15u;
        int s = jacobi(a, p);
        equal += s == legendre(a, p);
        squares += s == 1;
    }
    printf("  %ld of 20000 numbers are squares modulo 2^64 - 59\n", squares);
    CHECK(squares > 0 && squares < 20000 && equal == 20000);
}

int main(void)
{
    if (sieve_init(&sieve, LIMIT) != 0) {
        printf("could not allocate the sieve\n");
        return 1;
    }
    RUN(test_euler_criterion);
    RUN(test_law_of_quadratic_reciprocity);
    RUN(test_supplementary_laws);
    RUN(test_jacobi_symbol);
    RUN(test_symbol_one_does_not_mean_square);
    RUN(test_large_numbers);
    sieve_free(&sieve);
    CHECK_DONE();
}
