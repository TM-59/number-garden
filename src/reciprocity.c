/* Quadratic residues, the Legendre and the Jacobi symbol. Theory: docs/theory/04-reciprocity.md. */
#include "reciprocity.h"

#include "miller.h"

/* S10 */
int legendre(uint64_t a, uint64_t p)
{
    uint64_t power = mod_pow(a, (p - 1) / 2, p);
    return power == p - 1 ? -1 : (int)power;
}

/* S12: (a / n) with a reduced modulo n; factors 2 by the second supplement, then a and n are turned
 * over by the law. */
int jacobi(uint64_t a, uint64_t n)
{
    int sign = 1;
    a %= n;
    while (a) {
        while (a % 2 == 0) {
            a /= 2;
            if (n % 8 == 3 || n % 8 == 5) {
                sign = -sign;
            }
        }
        if (a % 4 == 3 && n % 4 == 3) {
            sign = -sign;
        }
        uint64_t t = n % a;
        n = a;
        a = t;
    }
    return n == 1 ? sign : 0;
}
