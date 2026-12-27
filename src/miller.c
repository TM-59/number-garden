/* Powers modulo n, Fermat's little theorem and the Miller-Rabin test.
 * Theory: docs/theory/02-miller-rabin.md. */
#include "miller.h"

__extension__ typedef unsigned __int128 Wide;

/* S05 */
uint64_t mod_mul(uint64_t a, uint64_t b, uint64_t m)
{
    if ((a | b) >> 32 == 0) {
        return a * b % m;
    }
    return (uint64_t)((Wide)a * b % m);
}

uint64_t mod_pow(uint64_t a, uint64_t e, uint64_t m)
{
    uint64_t power = 1 % m;
    for (a %= m; e; e >>= 1) {
        if (e & 1) {
            power = mod_mul(power, a, m);
        }
        a = mod_mul(a, a, m);
    }
    return power;
}

int fermat_passes(uint64_t n, uint64_t a)
{
    return mod_pow(a, n - 1, n) == 1;
}

/* S06: a^d = 1, or one of a^d, a^(2d), ..., a^(2^(s-1) d) is -1, where n - 1 = 2^s d. */
int miller_rabin_passes(uint64_t n, uint64_t a)
{
    uint64_t d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }
    uint64_t x = mod_pow(a, d, n);
    if (x == 1) {
        return 1;
    }
    for (int i = 0; i < s; i++) {
        if (x == n - 1) {
            return 1;
        }
        x = mod_mul(x, x, n);
    }
    return 0;
}

/* S07 */
int miller_rabin(uint64_t n)
{
    static const uint64_t base[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int k = 0; k < 12; k++) {
        if (n % base[k] == 0) {
            return n == base[k];
        }
    }
    if (n < 2) {
        return 0;
    }
    int bases = n < 3215031751u ? 4 : 12;
    for (int k = 0; k < bases; k++) {
        if (!miller_rabin_passes(n, base[k])) {
            return 0;
        }
    }
    return 1;
}

long strong_liars(long n)
{
    long count = 0;
    for (long a = 1; a < n; a++) {
        count += miller_rabin_passes((uint64_t)n, (uint64_t)a);
    }
    return count;
}

/* S05: Korselt's criterion. */
int is_carmichael(long n)
{
    long rest = n, factors = 0;
    if (n < 3 || n % 2 == 0) {
        return 0;
    }
    for (long p = 3; p * p <= rest; p += 2) {
        if (rest % p == 0) {
            rest /= p;
            factors++;
            if (rest % p == 0 || (n - 1) % (p - 1) != 0) {
                return 0;
            }
        }
    }
    if (rest > 1) {
        factors++;
        if ((n - 1) % (rest - 1) != 0) {
            return 0;
        }
    }
    return factors > 1;
}
