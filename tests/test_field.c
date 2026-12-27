/* Finite fields against theory: docs/theory/05-finite-fields.md (S13-S15). The counts come from
 * formulas written out here, the products in GF(256) from the AES standard. */
#include "../src/field.h"
#include "check.h"

#include <string.h>

static char seen[GF_LARGEST];

static int is_prime_number(int n)
{
    for (int d = 2; d * d <= n; d++) {
        if (n % d == 0) {
            return 0;
        }
    }
    return n > 1;
}

static long power(long base, int e)
{
    long x = 1;
    while (e-- > 0) {
        x *= base;
    }
    return x;
}

static long totient(long n)
{
    long phi = n;
    for (long d = 2; n > 1; d++) {
        if (n % d == 0) {
            phi -= phi / d;
            while (n % d == 0) {
                n /= d;
            }
        }
    }
    return phi;
}

static int moebius(int n)
{
    int mu = 1;
    for (int d = 2; n > 1; d++) {
        if (n % d == 0) {
            n /= d;
            mu = n % d == 0 ? 0 : -mu;
            while (n % d == 0) {
                n /= d;
            }
        }
    }
    return mu;
}

/* S13: the number of monic irreducible polynomials against Gauss's formula, p^n < 5000. */
static void test_number_of_irreducible_polynomials(void)
{
    static const int prime[5] = {2, 3, 5, 7, 11};
    int wrong = 0, cases = 0;
    for (int i = 0; i < 5; i++) {
        int p = prime[i];
        for (int n = 1; power(p, n) < 5000; n++) {
            long found = 0, sum = 0;
            for (long c = 0; c < power(p, n); c++) {
                found += poly_irreducible(p, n, c) == 1;
            }
            for (int d = 1; d <= n; d++) {
                sum += n % d == 0 ? moebius(d) * power(p, n / d) : 0;
            }
            wrong += found != sum / n;
            cases++;
        }
    }
    printf("  %d pairs (p, n), %d wrong\n", cases, wrong);
    CHECK(wrong == 0);
}

/* S13: the axioms, for every triple of elements of the fields with up to 32 elements. */
static void test_field_axioms(void)
{
    static const int size[15][2] = {{2, 1}, {3, 1}, {2, 2}, {5, 1},  {7, 1},  {2, 3},  {3, 2}, {11, 1},
                                    {13, 1}, {2, 4}, {17, 1}, {19, 1}, {5, 2}, {3, 3}, {2, 5}};
    long wrong = 0, triples = 0;
    for (int k = 0; k < 15; k++) {
        Field f;
        if (gf_init(&f, size[k][0], size[k][1]) != 0 || f.q != power(size[k][0], size[k][1])) {
            wrong++;
            continue;
        }
        for (long a = 0; a < f.q; a++) {
            long negative = 0, inverse = 0;
            wrong += gf_add(&f, a, 0) != a || gf_mul(&f, a, 1) != a || gf_mul(&f, a, 0) != 0;
            for (long b = 0; b < f.q; b++) {
                long sum = gf_add(&f, a, b), product = gf_mul(&f, a, b);
                negative += sum == 0;
                inverse += product == 1;
                wrong += sum < 0 || sum >= f.q || product < 0 || product >= f.q;
                wrong += sum != gf_add(&f, b, a) || product != gf_mul(&f, b, a);
                for (long c = 0; c < f.q; c++) {
                    long bc = gf_add(&f, b, c);
                    wrong += gf_add(&f, sum, c) != gf_add(&f, a, bc);
                    wrong += gf_mul(&f, product, c) != gf_mul(&f, a, gf_mul(&f, b, c));
                    wrong += gf_mul(&f, a, bc) != gf_add(&f, product, gf_mul(&f, a, c));
                    triples++;
                }
            }
            wrong += negative != 1 || inverse != (a != 0);
        }
    }
    printf("  %ld triples\n", triples);
    CHECK(wrong == 0);
}

/* S13: GF(256) is the field of the AES standard (FIPS 197): the same polynomial and products. */
static void test_the_field_of_aes(void)
{
    Field f;
    CHECK(gf_init(&f, 2, 8) == 0 && f.modulus == 0x1b);
    CHECK(gf_mul(&f, 0x57, 0x83) == 0xc1);
    CHECK(gf_mul(&f, 0x57, 0x13) == 0xfe);
    CHECK(gf_mul(&f, 0x53, 0xca) == 0x01);
}

/* S14: the powers of the primitive element are all non-zero elements, in every field up to 5000. */
static void test_primitive_element_generates_the_field(void)
{
    int fields = 0, complete = 0;
    long elements = 0;
    for (int p = 2; p < 5000; p++) {
        for (int n = 1; is_prime_number(p) && power(p, n) < 5000; n++) {
            Field f;
            fields++;
            if (gf_init(&f, p, n) != 0) {
                continue;
            }
            long g = gf_primitive(&f), x = 1, different = 0;
            memset(seen, 0, sizeof seen);
            for (long k = 0; k < f.q - 1; k++) {
                if (x > 0 && x < f.q && !seen[x]) {
                    seen[x] = 1;
                    different++;
                }
                x = gf_mul(&f, x, g);
            }
            complete += different == f.q - 1 && x == 1;
            elements += different;
        }
    }
    printf("  %d fields, %d generated completely, %ld elements\n", fields, complete, elements);
    CHECK(fields > 600 && complete == fields);
}

/* S14: phi(d) elements of order d for every divisor d of q - 1, and none of another order. */
static void test_number_of_elements_of_each_order(void)
{
    static const int size[6][2] = {{2, 8}, {2, 10}, {3, 6}, {5, 4}, {7, 3}, {1021, 1}};
    long wrong = 0;
    for (int k = 0; k < 6; k++) {
        static long count[1100];
        Field f;
        if (gf_init(&f, size[k][0], size[k][1]) != 0) {
            wrong++;
            continue;
        }
        memset(count, 0, sizeof count);
        for (long a = 1; a < f.q; a++) {
            long e = gf_order(&f, a);
            if (e < 1 || e >= f.q || gf_pow(&f, a, e) != 1) {
                wrong++;
            } else {
                count[e]++;
            }
        }
        for (long d = 1; d < f.q; d++) {
            wrong += count[d] != ((f.q - 1) % d == 0 ? totient(d) : 0);
        }
    }
    CHECK(wrong == 0);
}

/* S15: a -> a^p respects sums, and x^(p^d) = x has p^gcd(d, n) solutions. */
static void test_frobenius_map_and_subfields(void)
{
    static const int size[5][2] = {{2, 6}, {2, 8}, {3, 4}, {5, 3}, {13, 2}};
    long wrong = 0;
    for (int k = 0; k < 5; k++) {
        Field f;
        if (gf_init(&f, size[k][0], size[k][1]) != 0) {
            wrong++;
            continue;
        }
        for (long a = 0; a < f.q; a++) {
            for (long b = 0; b < f.q; b++) {
                wrong += gf_pow(&f, gf_add(&f, a, b), f.p) !=
                         gf_add(&f, gf_pow(&f, a, f.p), gf_pow(&f, b, f.p));
            }
        }
        for (int d = 1; d <= f.n; d++) {
            long fixed = 0;
            int g = d;
            while (d % g != 0 || f.n % g != 0) {
                g--;
            }
            for (long a = 0; a < f.q; a++) {
                fixed += gf_pow(&f, a, power(f.p, d)) == a;
            }
            wrong += fixed != power(f.p, g);
        }
    }
    CHECK(wrong == 0);
}

int main(void)
{
    RUN(test_number_of_irreducible_polynomials);
    RUN(test_field_axioms);
    RUN(test_the_field_of_aes);
    RUN(test_primitive_element_generates_the_field);
    RUN(test_number_of_elements_of_each_order);
    RUN(test_frobenius_map_and_subfields);
    CHECK_DONE();
}
