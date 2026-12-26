/* Stubs: the model is not written yet, so every check against theory fails. */
#include "primes.h"

#include <math.h>
#include <stddef.h>

int sieve_init(PrimeSieve *s, long limit)
{
    s->limit = limit;
    s->words = 0;
    s->bits = NULL;
    s->before = NULL;
    return 0;
}

void sieve_free(PrimeSieve *s)
{
    s->bits = NULL;
    s->before = NULL;
}

int is_prime(const PrimeSieve *s, long n)
{
    (void)s;
    (void)n;
    return -1;
}

long next_prime(const PrimeSieve *s, long n)
{
    (void)s;
    (void)n;
    return -2;
}

long prime_count(const PrimeSieve *s, long x)
{
    (void)s;
    (void)x;
    return -1;
}

double logarithmic_integral(double x)
{
    (void)x;
    return NAN;
}
