/* Stub: every answer is wrong until the model is written. */
#include "field.h"

int poly_irreducible(int p, int n, long lower)
{
    (void)p, (void)n, (void)lower;
    return -1;
}

int gf_init(Field *f, int p, int n)
{
    f->p = p;
    f->n = n;
    f->q = f->modulus = 0;
    return -2;
}

long gf_add(const Field *f, long a, long b)
{
    (void)f, (void)a, (void)b;
    return -1;
}

long gf_mul(const Field *f, long a, long b)
{
    (void)f, (void)a, (void)b;
    return -1;
}

long gf_pow(const Field *f, long a, long e)
{
    (void)f, (void)a, (void)e;
    return -1;
}

long gf_order(const Field *f, long a)
{
    (void)f, (void)a;
    return -1;
}

long gf_primitive(const Field *f)
{
    (void)f;
    return -1;
}
