/* The prime number theorem against theory: docs/theory/01-prime-number-theorem.md (S01-S04).
 * The tabulated values, trial division and an independent quadrature for li(x) are written out here
 * again, so a wrong count or formula in src/primes.c cannot pass. */
#include "../src/primes.h"
#include "check.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define LIMIT 100000000L

static PrimeSieve sieve;

/* pi(10^k) for k = 1..8 and li(10^k) - pi(10^k) rounded to the nearest integer. */
static const long PI_TABLE[8] = {4, 25, 168, 1229, 9592, 78498, 664579, 5761455};
static const long GAP_TABLE[8] = {2, 5, 10, 17, 38, 130, 339, 754};
static const double LI2 = 1.0451637801174927848;
static const double SOLDNER = 1.4513692348833810503;

static double pi(void)
{
    return acos(-1.0);
}

static long power10(int k)
{
    long x = 1;
    while (k-- > 0) {
        x *= 10;
    }
    return x;
}

static int trial_division(long n)
{
    if (n < 2) {
        return 0;
    }
    for (long d = 2; d * d <= n; d++) {
        if (n % d == 0) {
            return 0;
        }
    }
    return 1;
}

/* li(2) + integral of e^s / s from ln 2 to ln x, three-point Gauss-Legendre on 20000 cells. */
static double li_quadrature(double x)
{
    const int cells = 20000;
    const double node = sqrt(0.6), a = log(2.0), b = log(x), h = (b - a) / cells;
    double sum = 0;
    for (int i = 0; i < cells; i++) {
        double m = a + (i + 0.5) * h, d = 0.5 * h * node;
        sum += 8.0 / 9 * exp(m) / m + 5.0 / 9 * (exp(m - d) / (m - d) + exp(m + d) / (m + d));
    }
    return LI2 + 0.5 * h * sum;
}

/* S01: the sieve against trial division and against the table of pi(10^k). */
static void test_prime_counting_table(void)
{
    long count = 0;
    int agree = 1;
    for (long x = 0; x <= 10000; x++) {
        int p = trial_division(x);
        count += p;
        if (is_prime(&sieve, x) != p || prime_count(&sieve, x) != count) {
            agree = 0;
        }
    }
    CHECK(agree);
    for (int k = 1; k <= 8; k++) {
        long got = prime_count(&sieve, power10(k));
        printf("  pi(10^%d) = %ld (table %ld)\n", k, got, PI_TABLE[k - 1]);
        CHECK(got == PI_TABLE[k - 1]);
    }
    long last = LIMIT;
    while (last > 2 && !trial_division(last)) {
        last--;
    }
    CHECK(is_prime(&sieve, last) == 1);
    CHECK(next_prime(&sieve, last) == -1);
    CHECK(next_prime(&sieve, 1) == 2 && next_prime(&sieve, 2) == 3 && next_prime(&sieve, 89) == 97);
}

/* S02: Ramanujan's series against the quadrature, the zero at Soldner's constant, the table. */
static void test_logarithmic_integral(void)
{
    CHECK_REL(logarithmic_integral(2.0), LI2, 1e-10);
    for (int k = 1; k <= 8; k++) {
        double x = (double)power10(k);
        CHECK_REL(logarithmic_integral(x), li_quadrature(x), 1e-10);
    }
    CHECK_LE(fabs(logarithmic_integral(SOLDNER)), 1e-12);
    for (int k = 1; k <= 8; k++) {
        double gap = logarithmic_integral((double)power10(k)) - (double)prime_count(&sieve, power10(k));
        printf("  li - pi at 10^%d = %.4f (table %ld)\n", k, gap, GAP_TABLE[k - 1]);
        CHECK(fabs(gap - (double)GAP_TABLE[k - 1]) <= 0.5);
    }
}

/* S03: |1 - pi/li| falls at every power of ten; pi ln x / x falls from 10^3 and stays above 1. */
static void test_ratio_approaches_one(void)
{
    double prev = INFINITY, prev_log = INFINITY, distance = NAN;
    int falls = 1, falls_log = 1;
    for (int k = 1; k <= 8; k++) {
        double x = (double)power10(k), n = (double)prime_count(&sieve, power10(k));
        distance = fabs(1 - n / logarithmic_integral(x));
        double r = n * log(x) / x;
        printf("  10^%d: pi/li = %.9f, pi ln x / x = %.9f\n", k, n / logarithmic_integral(x), r);
        if (!(distance < prev)) {
            falls = 0;
        }
        prev = distance;
        if (k >= 3) {
            if (!(r < prev_log && r > 1)) {
                falls_log = 0;
            }
            prev_log = r;
        }
    }
    CHECK(falls);
    CHECK(falls_log);
    CHECK_LE(distance, 2e-4);
}

/* S04: the bounds at the end of each interval between consecutive primes where they are tightest. */
static void test_explicit_bounds(void)
{
    long n = 0, primes = 0, last = 0;
    int lower = 1, upper = 1, below_li = 1, schoenfeld = 1;
    for (long p = next_prime(&sieve, 1); p > 0; p = next_prime(&sieve, p)) {
        n++;
        primes++;
        last = p;
        double x = (double)p, li = logarithmic_integral(x), lx = log(x);
        if (n != prime_count(&sieve, p)) {
            lower = upper = below_li = schoenfeld = 0;
        }
        if (p >= 19 && !((double)(n - 1) > x / lx)) {
            lower = 0;
        }
        if (!((double)n < 1.25506 * x / lx)) {
            upper = 0;
        }
        if (!(li > (double)n)) {
            below_li = 0;
        }
        if (p >= 2657 && !(li - (double)(n - 1) < sqrt(x) * lx / (8 * pi()))) {
            schoenfeld = 0;
        }
    }
    /* The last interval [last prime, 10^8]: pi is n, the bounds are tightest at x = 10^8. */
    double x = (double)LIMIT, lx = log(x), li = logarithmic_integral(x);
    if (!((double)n > x / lx && li - (double)n < sqrt(x) * lx / (8 * pi()))) {
        lower = schoenfeld = 0;
    }
    /* Every flag also needs the walk to have met all the primes, so an empty walk cannot pass. */
    int walked = primes == PI_TABLE[7];
    printf("  %ld primes checked, the last %ld\n", primes, last);
    CHECK(walked);
    CHECK(walked && lower);
    CHECK(walked && upper);
    CHECK(walked && below_li);
    CHECK(walked && schoenfeld);
}

int main(void)
{
    if (sieve_init(&sieve, LIMIT) != 0) {
        printf("could not allocate the sieve\n");
        return 1;
    }
    RUN(test_prime_counting_table);
    RUN(test_logarithmic_integral);
    RUN(test_ratio_approaches_one);
    RUN(test_explicit_bounds);
    sieve_free(&sieve);
    CHECK_DONE();
}
