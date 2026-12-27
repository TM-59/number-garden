/* Counting colourings up to symmetry. Theory: docs/theory/06-burnside.md. */
#include "burnside.h"

#include <string.h>

static long power(long base, int e)
{
    long x = 1;
    while (e-- > 0) {
        x *= base;
    }
    return x;
}

static int gcd(int a, int b)
{
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

/* S16: every element found is multiplied by every generator; in a finite group inverses are powers. */
int group_generate(const int *generators, int count, int n, int *elements, int most)
{
    int order = 1;
    if (n < 1 || n > GROUP_PLACES || most < 1) {
        return -1;
    }
    for (int i = 0; i < n; i++) {
        elements[i] = i;
    }
    for (int e = 0; e < order; e++) {
        for (int g = 0; g < count; g++) {
            int product[GROUP_PLACES], known = 0;
            for (int i = 0; i < n; i++) {
                product[i] = generators[g * n + elements[e * n + i]];
            }
            for (int f = 0; f < order && !known; f++) {
                known = memcmp(product, elements + f * n, (size_t)n * sizeof *product) == 0;
            }
            if (!known) {
                if (order == most) {
                    return -1;
                }
                memcpy(elements + order++ * n, product, (size_t)n * sizeof *product);
            }
        }
    }
    return order;
}

long fixed_colourings(const int *g, int n, int k)
{
    int seen[GROUP_PLACES] = {0}, cycles = 0;
    for (int i = 0; i < n; i++) {
        cycles += !seen[i];
        for (int j = i; !seen[j]; j = g[j]) {
            seen[j] = 1;
        }
    }
    return power(k, cycles);
}

long count_orbits(const int *elements, int order, int n, int k)
{
    long sum = 0;
    for (int e = 0; e < order; e++) {
        sum += fixed_colourings(elements + e * n, n, k);
    }
    return sum / order;
}

/* S18: a place is a point with coordinates -1, 0, 1 of which kind are not 0. The quarter turns
 * (x, y, z) -> (-y, x, z) and (x, -z, y) generate all rotations. */
int cube_group(int kind, int *elements, int *n)
{
    int point[12][3], turn[2 * 12], places = 0;
    if (kind < 1 || kind > 3) {
        return -1;
    }
    for (int c = 0; c < 27; c++) {
        int x = c % 3 - 1, y = c / 3 % 3 - 1, z = c / 9 - 1;
        if (x * x + y * y + z * z == kind) {
            point[places][0] = x;
            point[places][1] = y;
            point[places++][2] = z;
        }
    }
    for (int i = 0; i < places; i++) {
        const int *p = point[i];
        const int to[2][3] = {{-p[1], p[0], p[2]}, {p[0], -p[2], p[1]}};
        for (int t = 0; t < 2; t++) {
            for (int j = 0; j < places; j++) {
                if (memcmp(point[j], to[t], sizeof to[t]) == 0) {
                    turn[t * places + i] = j;
                }
            }
        }
    }
    *n = places;
    return group_generate(turn, 2, places, elements, 24);
}

/* S17: the turns by j places have gcd(j, n) cycles. */
long necklaces(int n, int k)
{
    long sum = 0;
    for (int j = 1; j <= n; j++) {
        sum += power(k, gcd(j, n));
    }
    return sum / n;
}

/* S17: n turns and n reflections. */
long bracelets(int n, int k)
{
    long turns = necklaces(n, k) * n;
    long flips = n % 2 ? n * power(k, (n + 1) / 2) : n / 2 * (k + 1) * power(k, n / 2);
    return (turns + flips) / (2 * n);
}
