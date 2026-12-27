/* Finite fields with p^n elements. Theory: docs/theory/05-finite-fields.md. */
#include "field.h"

/* The coefficients of the polynomial written as a, n of them. */
static void digits(int p, int n, long a, int *c)
{
    for (int i = 0; i < n; i++) {
        c[i] = (int)(a % p);
        a /= p;
    }
}

static long number(int p, int n, const int *c)
{
    long a = 0;
    for (int i = n - 1; i >= 0; i--) {
        a = a * p + c[i];
    }
    return a;
}

/* Reduce c, of degree top, modulo the monic polynomial X^n + m. */
static void reduce(int p, int n, const int *m, int *c, int top)
{
    for (int i = top; i >= n; i--) {
        for (int j = 0; c[i] && j < n; j++) {
            c[i - n + j] = (int)((c[i - n + j] + (long)(p - c[i]) * m[j]) % p);
        }
        c[i] = 0;
    }
}

/* S13: divide by every monic polynomial of degree 1 to n / 2. */
int poly_irreducible(int p, int n, long lower)
{
    long count = p;
    for (int d = 1; 2 * d <= n; d++, count *= p) {
        for (long divisor = 0; divisor < count; divisor++) {
            int c[GF_DEGREE + 1], m[GF_DEGREE], rest = 0;
            digits(p, n, lower, c);
            c[n] = 1;
            digits(p, d, divisor, m);
            reduce(p, d, m, c, n);
            for (int i = 0; i < d; i++) {
                rest |= c[i];
            }
            if (!rest) {
                return 0;
            }
        }
    }
    return 1;
}

int gf_init(Field *f, int p, int n)
{
    long q = 1;
    if (p < 2 || n < 1) {
        return -1;
    }
    for (int d = 2; d <= p / d; d++) {
        if (p % d == 0) {
            return -1;
        }
    }
    for (int i = 0; i < n; i++) {
        if (q > GF_LARGEST / p) {
            return -1;
        }
        q *= p;
    }
    *f = (Field){p, n, q, 0};
    while (!poly_irreducible(p, n, f->modulus)) {
        f->modulus++;
    }
    return 0;
}

long gf_add(const Field *f, long a, long b)
{
    int x[GF_DEGREE], y[GF_DEGREE];
    digits(f->p, f->n, a, x);
    digits(f->p, f->n, b, y);
    for (int i = 0; i < f->n; i++) {
        x[i] = (x[i] + y[i]) % f->p;
    }
    return number(f->p, f->n, x);
}

long gf_mul(const Field *f, long a, long b)
{
    int x[GF_DEGREE] = {0}, y[GF_DEGREE] = {0}, m[GF_DEGREE] = {0}, c[2 * GF_DEGREE] = {0};
    digits(f->p, f->n, a, x);
    digits(f->p, f->n, b, y);
    digits(f->p, f->n, f->modulus, m);
    for (int i = 0; i < f->n; i++) {
        for (int j = 0; j < f->n; j++) {
            c[i + j] = (int)((c[i + j] + (long)x[i] * y[j]) % f->p);
        }
    }
    reduce(f->p, f->n, m, c, 2 * f->n - 2);
    return number(f->p, f->n, c);
}

/* S15 */
long gf_pow(const Field *f, long a, long e)
{
    long x = 1;
    for (; e; e >>= 1) {
        if (e & 1) {
            x = gf_mul(f, x, a);
        }
        a = gf_mul(f, a, a);
    }
    return x;
}

/* S14: the order divides q - 1; prime factors are taken out as long as the power stays 1. */
long gf_order(const Field *f, long a)
{
    long order = f->q - 1, rest = order;
    for (long d = 2; rest > 1; d++) {
        if (d > rest / d) {
            d = rest; /* what is left is prime */
        }
        while (rest % d == 0) {
            rest /= d;
            if (gf_pow(f, a, order / d) == 1) {
                order /= d;
            }
        }
    }
    return order;
}

long gf_primitive(const Field *f)
{
    long a = 1;
    while (gf_order(f, a) != f->q - 1) {
        a++;
    }
    return a;
}
