/* Counting up to symmetry against theory: docs/theory/06-burnside.md (S16-S18). The enumeration
 * writes down every colouring and compares it with its images; it uses no formula. */
#include "../src/burnside.h"
#include "check.h"

enum { MOST = 24 };

static long power(long base, int e)
{
    long x = 1;
    while (e-- > 0) {
        x *= base;
    }
    return x;
}

/* The colouring c, a number with n digits in base k, after place i has moved to g[i]. */
static long moved(const int *g, int n, int k, long c)
{
    long image = 0;
    for (int i = 0; i < n; i++) {
        image += c % k * power(k, g[i]);
        c /= k;
    }
    return image;
}

/* The colourings that are the smallest among their images: one for each orbit. */
static long enumerate(const int *elements, int order, int n, int k)
{
    long orbits = 0;
    for (long c = 0; c < power(k, n); c++) {
        int smallest = 1;
        for (int e = 0; e < order && smallest; e++) {
            smallest = moved(elements + e * n, n, k, c) >= c;
        }
        orbits += smallest;
    }
    return orbits;
}

/* The rotations of n beads, and the reflections as well when both is set; written out directly. */
static int ring_group(int n, int both, int *elements)
{
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) {
            elements[j * n + i] = (i + j) % n;
            elements[(n + j) * n + i] = (2 * n - 1 - i + j) % n;
        }
    }
    return both ? 2 * n : n;
}

/* S16: the group made from generators is closed and has the known order. */
static void test_generated_groups(void)
{
    static int all[120 * 5];
    const int ring[2][5] = {{1, 2, 3, 4, 0}, {4, 3, 2, 1, 0}}, swap[2][5] = {{1, 2, 3, 4, 0}, {1, 0, 2, 3, 4}};
    CHECK(group_generate(ring[0], 1, 5, all, 120) == 5);
    CHECK(group_generate(ring[0], 2, 5, all, 120) == 10);
    CHECK(group_generate(swap[0], 2, 5, all, 120) == 120);
    CHECK(group_generate(swap[0], 2, 5, all, 119) == -1);
    int order = group_generate(swap[0], 2, 5, all, 120), twice = 0;
    for (int a = 0; a < order; a++) {
        for (int b = 0; b < a; b++) {
            int same = 0;
            for (int i = 0; i < 5; i++) {
                same += all[a * 5 + i] == all[b * 5 + i];
            }
            twice += same == 5;
        }
    }
    CHECK(order == 120 && twice == 0);
}

/* S16: fixed colourings against counting them; orbit times stabiliser is the order of the group. */
static void test_fixed_colourings_and_stabilisers(void)
{
    long wrong = 0;
    for (int kind = 1; kind <= 3; kind++) {
        int g[MOST * 12], n, order = cube_group(kind, g, &n);
        if (order != 24 || n != (kind == 1 ? 6 : kind == 2 ? 12 : 8)) {
            wrong++;
            continue;
        }
        long size = power(2, n), stabilisers = 0;
        for (int e = 0; e < order; e++) {
            long fixed = 0;
            for (long c = 0; c < size; c++) {
                fixed += moved(g + e * n, n, 2, c) == c;
            }
            wrong += fixed_colourings(g + e * n, n, 2) != fixed;
            stabilisers += fixed;
        }
        for (long c = 0; c < size; c++) {
            long image[MOST], different = 0, fixed = 0;
            for (int e = 0; e < order; e++) {
                int known = 0;
                image[e] = moved(g + e * n, n, 2, c);
                for (int f = 0; f < e; f++) {
                    known |= image[f] == image[e];
                }
                different += !known;
                fixed += image[e] == c;
            }
            wrong += different * fixed != order;
        }
        wrong += stabilisers % order != 0;
    }
    CHECK(wrong == 0);
}

/* S17: necklaces and bracelets with 1 to 5 colours, as long as there are at most 100 000 strings. */
static void test_necklaces_against_enumeration(void)
{
    static int g[2 * 16 * 16];
    long wrong = 0, cases = 0;
    for (int k = 1; k <= 5; k++) {
        for (int n = 1; n <= 16 && power(k, n) <= 100000; n++) {
            long turned = enumerate(g, ring_group(n, 0, g), n, k);
            long flipped = enumerate(g, ring_group(n, 1, g), n, k);
            wrong += necklaces(n, k) != turned || bracelets(n, k) != flipped;
            wrong += count_orbits(g, n, n, k) != turned || count_orbits(g, 2 * n, n, k) != flipped;
            cases++;
        }
    }
    printf("  %ld pairs (n, k), %ld wrong\n", cases, wrong);
    CHECK(wrong == 0);
}

/* S17: for a prime p, k^p - k strings fall into necklaces of p strings: Fermat's theorem again. */
static void test_necklaces_with_a_prime_number_of_beads(void)
{
    static const int prime[6] = {2, 3, 5, 7, 11, 13};
    int wrong = 0;
    for (int i = 0; i < 6; i++) {
        for (int k = 1; k <= 9; k++) {
            long rest = power(k, prime[i]) - k;
            wrong += rest % prime[i] != 0 || necklaces(prime[i], k) != rest / prime[i] + k;
        }
    }
    CHECK(wrong == 0);
}

/* S18: the cube with 1 to 9 colours against the three polynomials, and against enumeration. */
static void test_colourings_of_the_cube(void)
{
    for (int kind = 1; kind <= 3; kind++) {
        int g[MOST * 12] = {0}, n, order = cube_group(kind, g, &n), wrong = order != 24, tried = 0;
        for (long k = 1; k <= 9 && !wrong; k++) {
            long k2 = k * k, k3 = k2 * k, k4 = k2 * k2, k6 = k3 * k3;
            long want = kind == 1   ? (k6 + 3 * k4 + 12 * k3 + 8 * k2) / 24
                        : kind == 2 ? (k6 * k6 + 6 * k6 * k + 3 * k6 + 8 * k4 + 6 * k3) / 24
                                    : (k4 * k4 + 17 * k4 + 6 * k2) / 24;
            wrong += count_orbits(g, order, n, (int)k) != want;
            if (power(k, n) <= 600000) {
                wrong += enumerate(g, order, n, (int)k) != want;
                tried++;
            }
        }
        printf("  %d places: enumerated with up to %d colours\n", n, tried);
        CHECK(!wrong && tried >= 3);
    }
}

int main(void)
{
    RUN(test_generated_groups);
    RUN(test_fixed_colourings_and_stabilisers);
    RUN(test_necklaces_against_enumeration);
    RUN(test_necklaces_with_a_prime_number_of_beads);
    RUN(test_colourings_of_the_cube);
    CHECK_DONE();
}
