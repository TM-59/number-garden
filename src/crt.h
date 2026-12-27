/* Inverses modulo m and the Chinese remainder theorem. Theory: docs/theory/03-chinese-remainder.md. */
#ifndef CRT_H
#define CRT_H

#include <stdint.h>

/* The inverse of a modulo m in 0..m-1, or 0 when gcd(a, m) > 1; m >= 2. */
uint64_t mod_inverse(uint64_t a, uint64_t m);

/* Solve x = r[i] mod m[i] for i < k, m[i] >= 1; the moduli need not be coprime. On success *x is the
 * smallest solution >= 0 and *period the least common multiple of the moduli.
 * Returns 0 on success, 1 when there is no solution, -1 when the period does not fit into 64 bits. */
int crt_solve(const uint64_t *r, const uint64_t *m, int k, uint64_t *x, uint64_t *period);

#endif
