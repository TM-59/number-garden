/* Inverses modulo m and the Chinese remainder theorem. Theory: docs/theory/03-chinese-remainder.md. */
#include "crt.h"

#include "miller.h"

static uint64_t gcd(uint64_t a, uint64_t b)
{
    while (b) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

/* S08: Euclid's algorithm; u and v are the factors of a, kept modulo m so that no sign is needed. */
uint64_t mod_inverse(uint64_t a, uint64_t m)
{
    uint64_t p = m, q = a % m, u = 0, v = 1;
    while (q) {
        uint64_t t = p / q, rest = p % q, step = mod_mul(t % m, v, m);
        uint64_t w = u >= step ? u - step : u + (m - step);
        p = q;
        q = rest;
        u = v;
        v = w;
    }
    return p == 1 ? u : 0;
}

/* S08, S09: x0 + P t = r mod m has the solution t = (r - x0) / g * (P / g)^-1 mod m / g. */
int crt_solve(const uint64_t *r, const uint64_t *m, int k, uint64_t *x, uint64_t *period)
{
    *x = 0;
    *period = 1;
    for (int i = 0; i < k; i++) {
        uint64_t g = gcd(*period, m[i]), n = m[i] / g, t = 0;
        uint64_t want = r[i] % m[i], have = *x % m[i];
        uint64_t gap = want >= have ? want - have : want + (m[i] - have);
        if (gap % g != 0) {
            return 1;
        }
        if (n > UINT64_MAX / *period) {
            return -1;
        }
        if (n > 1) {
            t = mod_mul(gap / g % n, mod_inverse(*period / g, n), n);
        }
        *x += *period * t; /* below period * n */
        *period *= n;
    }
    return 0;
}
