/* Finite fields with p^n elements. Theory: docs/theory/05-finite-fields.md.
 * A polynomial c0 + c1 X + ... over the integers modulo p is written as the number c0 + c1 p + ...,
 * so the elements of the field are the numbers 0 to q - 1, with 0 and 1 as usual. */
#ifndef FIELD_H
#define FIELD_H

enum { GF_DEGREE = 16 };
#define GF_LARGEST 65536L

typedef struct {
    int p, n;
    long q;       /* p^n */
    long modulus; /* the lower coefficients of the monic polynomial of degree n that is set to 0 */
} Field;

/* 1 when X^n + (the polynomial written as lower) has no factor of a degree from 1 to n - 1;
 * p prime, 1 <= n <= GF_DEGREE, 0 <= lower < p^n. */
int poly_irreducible(int p, int n, long lower);

/* The field with p^n elements, made with the first irreducible polynomial. Returns 0 on success, -1
 * when p is not prime, n < 1 or p^n > GF_LARGEST. */
int gf_init(Field *f, int p, int n);

long gf_add(const Field *f, long a, long b);
long gf_mul(const Field *f, long a, long b);
long gf_pow(const Field *f, long a, long e);

/* The smallest e >= 1 with a^e = 1, for a != 0. */
long gf_order(const Field *f, long a);

/* The smallest primitive element: one whose powers are all q - 1 non-zero elements. */
long gf_primitive(const Field *f);

#endif
