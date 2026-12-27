/* Fermat's little theorem and the Miller-Rabin test against theory: docs/theory/02-miller-rabin.md
 * (S05-S07). The tables, the formula for the number of liars and the multiplication by addition are
 * written out here, independently of src/miller.c. */
#include "../src/miller.h"
#include "../src/primes.h"
#include "check.h"

#define LIMIT 10000000L

static PrimeSieve sieve;

static uint64_t splitmix64(uint64_t *x)
{
    uint64_t z = (*x += 0x9e3779b97f4a7c15u);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9u;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebu;
    return z ^ (z >> 31);
}

static long gcd(long a, long b)
{
    while (b) {
        long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

/* S05: products and powers against sums and products taken one at a time. */
static void test_modular_arithmetic(void)
{
    uint64_t seed = 1, wrong = 0;
    for (int k = 0; k < 20000; k++) {
        /* (x + y) b = x b + y b and (m - a)(m - b) = a b, on numbers up to 2^64 */
        uint64_t m = splitmix64(&seed) | 1, a = splitmix64(&seed) % m, b = splitmix64(&seed) % m;
        uint64_t half = a / 2, rest = a - half;
        uint64_t p = mod_mul(half, b, m), q = mod_mul(rest, b, m);
        uint64_t sum = p >= m - q ? p - (m - q) : p + q;
        wrong += mod_mul(a, b, m) != sum || mod_mul(m - a, m - b, m) != sum;
    }
    for (uint64_t m = 1; m < 200; m++) {
        for (uint64_t a = 0; a < m; a++) {
            uint64_t power = 1 % m;
            for (uint64_t e = 0; e < 20; e++) {
                wrong += mod_pow(a, e, m) != power || mod_mul(a, power, m) != a * power % m;
                power = power * a % m;
            }
        }
    }
    CHECK(wrong == 0);
}

/* S05: a^(p - 1) = 1 for every base below every prime p < 3000. */
static void test_fermat_little_theorem(void)
{
    long tried = 0, held = 0;
    for (long p = 2; p < 3000; p = next_prime(&sieve, p)) {
        for (long a = 1; a < p; a++) {
            tried++;
            held += fermat_passes((uint64_t)p, (uint64_t)a) == 1;
        }
    }
    printf("  %ld pairs (a, p), %ld with a^(p - 1) = 1\n", tried, held);
    CHECK(held == tried);
}

/* S05: composite numbers that pass for the base 2, and the Carmichael numbers. */
static void test_fermat_pseudoprimes_and_carmichael_numbers(void)
{
    static const long pseudo[5] = {3, 22, 78, 245, 750}, strong[5] = {0, 5, 16, 46, 162};
    static const long carmichael[5] = {1, 7, 16, 43, 105};
    static const long first[16] = {561,   1105,  1729,  2465,  2821,  6601,  8911,  10585,
                                   15841, 29341, 41041, 46657, 52633, 62745, 63973, 75361};
    long fermat = 0, miller = 0, count = 0, power = 1000;
    int k = 0, listed = 1;
    for (long n = 3; n <= LIMIT; n += 2) {
        if (!is_prime(&sieve, n) && fermat_passes((uint64_t)n, 2) != 0) {
            fermat++;
            miller += miller_rabin_passes((uint64_t)n, 2);
            if (is_carmichael(n)) {
                listed &= count >= 16 || first[count] == n;
                count++;
            }
        }
        if (n + 1 == power) {
            printf("  up to %ld: %ld pseudoprimes, %ld strong ones, %ld Carmichael numbers\n", power,
                   fermat, miller, count);
            CHECK(fermat == pseudo[k] && miller == strong[k] && count == carmichael[k]);
            power *= 10;
            k++;
        }
    }
    CHECK(k == 5 && listed);
}

/* S06: every Carmichael number fails for some base, and at least 3/4 of the bases expose it. */
static void test_miller_rabin_catches_carmichael_numbers(void)
{
    int seen = 0, caught = 1;
    for (long n = 3; n < 100000; n += 2) {
        if (is_carmichael(n) == 1) {
            seen++;
            caught &= miller_rabin((uint64_t)n) == 0 && 4 * strong_liars(n) <= n - 1;
        }
    }
    CHECK(seen == 16);
    CHECK(seen == 16 && caught);
}

/* S06: the number of liars against Monier's formula and Rabin's bound phi(n) / 4. */
static void test_number_of_strong_liars(void)
{
    long wrong = 0, above = 0, equal = 0;
    for (long n = 9; n < 3000; n += 2) {
        if (is_prime(&sieve, n)) {
            continue;
        }
        long odd = n - 1, twos = 0, rest = n, phi = n, factors = 0, product = 1, least = 64;
        while (odd % 2 == 0) {
            odd /= 2;
            twos++;
        }
        for (long p = 3; rest > 1; p += 2) {
            if (rest % p == 0) {
                long d = p - 1, v = 0;
                while (d % 2 == 0) {
                    d /= 2;
                    v++;
                }
                product *= gcd(odd, d);
                least = v < least ? v : least;
                phi -= phi / p;
                factors++;
                while (rest % p == 0) {
                    rest /= p;
                }
            }
        }
        long liars = product;
        for (long i = 0, power = 1; i < least; i++, power <<= factors) {
            liars += product * power; /* 1 + sum of 2^(i r), i < least */
        }
        long got = strong_liars(n);
        wrong += got != liars || twos < 1;
        above += got < 1 || (n > 9 && 4 * got > phi);
        equal += 4 * got == phi;
    }
    printf("  composite numbers below 3000: %ld reach phi(n) / 4\n", equal);
    CHECK(wrong == 0);
    CHECK(above == 0);
    CHECK(equal > 0);
}

/* S07: the test against the sieve for every n up to 10^7. */
static void test_miller_rabin_agrees_with_the_sieve(void)
{
    long different = 0, primes = 0;
    for (long n = 0; n <= LIMIT; n++) {
        int got = miller_rabin((uint64_t)n);
        different += got != is_prime(&sieve, n);
        primes += got == 1;
    }
    printf("  %ld numbers tested, %ld called prime, %ld differ from the sieve\n", LIMIT + 1, primes,
           different);
    CHECK(different == 0);
    CHECK(primes == 664579);
}

/* S07: large numbers whose nature is known. */
static void test_miller_rabin_beyond_the_sieve(void)
{
    /* passes for 2, 3, 5 and 7; passes for the first nine primes */
    const uint64_t four = 3215031751u, nine = 3825123056546413051u;
    CHECK(four == 151ull * 751 * 28351 && nine == 149491ull * 747451 * 34233211);
    int all = 1;
    for (uint64_t a = 2; a <= 23; a++) {
        if (is_prime(&sieve, (long)a)) {
            all &= miller_rabin_passes(nine, a) == 1 && (a > 7 || miller_rabin_passes(four, a) == 1);
        }
    }
    CHECK(all);
    CHECK(miller_rabin(four) == 0 && miller_rabin(nine) == 0);
    CHECK(miller_rabin(2305843009213693951u) == 1);  /* 2^61 - 1 */
    CHECK(miller_rabin(18446744073709551557u) == 1); /* 2^64 - 59, the largest prime below 2^64 */
    int composite = 1;
    for (uint64_t k = 1; k < 59; k++) {
        composite &= miller_rabin(0 - k) == 0; /* 2^64 - k */
    }
    CHECK(composite);
    CHECK(miller_rabin(2147483647ull * 4294967291ull) == 0);
}

int main(void)
{
    if (sieve_init(&sieve, LIMIT) != 0) {
        printf("could not allocate the sieve\n");
        return 1;
    }
    RUN(test_modular_arithmetic);
    RUN(test_fermat_little_theorem);
    RUN(test_fermat_pseudoprimes_and_carmichael_numbers);
    RUN(test_miller_rabin_catches_carmichael_numbers);
    RUN(test_number_of_strong_liars);
    RUN(test_miller_rabin_agrees_with_the_sieve);
    RUN(test_miller_rabin_beyond_the_sieve);
    sieve_free(&sieve);
    CHECK_DONE();
}
