/* Stub: every answer is wrong until the model is written. */
#include "crt.h"

uint64_t mod_inverse(uint64_t a, uint64_t m)
{
    (void)a;
    return m;
}

int crt_solve(const uint64_t *r, const uint64_t *m, int k, uint64_t *x, uint64_t *period)
{
    (void)r, (void)m, (void)k;
    *x = *period = 0;
    return -2;
}
