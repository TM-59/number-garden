/* The sieve of Eratosthenes on the odd numbers and the logarithmic integral:
 * docs/theory/01-prime-number-theorem.md. */
#include "primes.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Number of set bits of w (the parallel bit count). */
static long popcount(uint64_t w)
{
    w = w - ((w >> 1) & 0x5555555555555555u);
    w = (w & 0x3333333333333333u) + ((w >> 2) & 0x3333333333333333u);
    w = (w + (w >> 4)) & 0x0f0f0f0f0f0f0f0fu;
    return (long)((w * 0x0101010101010101u) >> 56);
}

static int bit(const PrimeSieve *s, long i)
{
    return (int)((s->bits[i >> 6] >> (i & 63)) & 1u);
}

int sieve_init(PrimeSieve *s, long limit)
{
    if (limit < 2) {
        limit = 2;
    }
    long odds = (limit + 1) / 2; /* 1, 3, 5, ..., the largest odd number <= limit */
    s->limit = limit;
    s->words = (odds + 63) / 64;
    s->bits = malloc((size_t)s->words * sizeof *s->bits);
    s->before = malloc((size_t)(s->words + 1) * sizeof *s->before);
    if (!s->bits || !s->before) {
        sieve_free(s);
        return -1;
    }
    memset(s->bits, 0xff, (size_t)s->words * sizeof *s->bits);
    s->bits[0] &= ~(uint64_t)1; /* 1 is not prime */
    if (odds % 64) {
        s->bits[s->words - 1] &= ((uint64_t)1 << (odds % 64)) - 1;
    }
    /* Odd p = 2i + 1 with p^2 <= limit: strike out p^2, p^2 + 2p, ... (the even multiples are not
     * stored). p^2 has index (p^2 - 1) / 2 and a step of 2p is a step of p in the index. */
    for (long i = 1;; i++) {
        long p = 2 * i + 1;
        if (p * p > limit) {
            break;
        }
        if (bit(s, i)) {
            for (long j = (p * p - 1) / 2; j < odds; j += p) {
                s->bits[j >> 6] &= ~((uint64_t)1 << (j & 63));
            }
        }
    }
    s->before[0] = 0;
    for (long w = 0; w < s->words; w++) {
        s->before[w + 1] = s->before[w] + popcount(s->bits[w]);
    }
    return 0;
}

void sieve_free(PrimeSieve *s)
{
    free(s->bits);
    free(s->before);
    s->bits = NULL;
    s->before = NULL;
    s->words = 0;
}

int is_prime(const PrimeSieve *s, long n)
{
    if (n == 2) {
        return 1;
    }
    if (n < 2 || n % 2 == 0 || n > s->limit) {
        return 0;
    }
    return bit(s, n / 2);
}

long next_prime(const PrimeSieve *s, long n)
{
    if (n < 2) {
        return 2;
    }
    long i = (n + 1) / 2; /* the first odd number above n, 2i + 1, has index (n + 1) / 2 */
    long odds = (s->limit + 1) / 2;
    while (i < odds) {
        uint64_t w = s->bits[i >> 6] >> (i & 63);
        if (w) {
            while (!(w & 1u)) {
                w >>= 1;
                i++;
            }
            return 2 * i + 1;
        }
        i = (i | 63) + 1; /* the start of the next word */
    }
    return -1;
}

long prime_count(const PrimeSieve *s, long x)
{
    if (x < 2) {
        return 0;
    }
    long i = (x - 1) / 2; /* index of the largest odd number <= x */
    long w = i >> 6;
    uint64_t mask = (i & 63) == 63 ? ~(uint64_t)0 : ((uint64_t)1 << ((i & 63) + 1)) - 1;
    return 1 + s->before[w] + popcount(s->bits[w] & mask);
}

double logarithmic_integral(double x)
{
    const double gamma = 0.57721566490153286061;
    double y = log(x), term = 1, inner = 0, sum = 0;
    for (int n = 1; n < 400; n++) {
        /* term = (-1)^(n-1) y^n / (n! 2^(n-1)); inner = sum of 1 / (2k + 1) for k <= (n - 1) / 2. */
        term *= (n == 1 ? y : -y / (2.0 * n));
        if ((n - 1) % 2 == 0) {
            inner += 1.0 / n;
        }
        double add = term * inner;
        sum += add;
        if (n > y && fabs(add) < 1e-17 * fabs(sum)) {
            break;
        }
    }
    return gamma + log(y) + sqrt(x) * sum;
}
