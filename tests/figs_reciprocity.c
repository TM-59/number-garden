/* Figures and measured values of docs/theory/04-reciprocity.md. */
#include "../src/miller.h"
#include "../src/reciprocity.h"
#include "../src/svg.h"
#include "figs.h"

#include <stdio.h>

/* S10: the squares modulo each odd prime below 100. */
static int squares(void)
{
    static double x[2][1200], y[2][1200];
    int m[2] = {0};
    for (uint64_t p = 3; p < 100; p += 2) {
        int side = p % 4 == 3, count = 0;
        for (uint64_t a = 1; miller_rabin(p) && a < p; a++) {
            if (legendre(a, p) == 1) {
                x[side][m[side]] = (double)p;
                y[side][m[side]++] = (double)a;
                count++;
            }
        }
        if (count && p < 30) {
            fprintf(values, "| squares | p = %d | %d of %d residues are squares |\n", (int)p, count,
                    (int)p - 1);
        }
    }
    const double lx[2] = {0, 100}, ly[2] = {0, 50};
    Series s[3] = {{"p / 2", lx, ly, 2, "#bbbbbb", SVG_LINE},
                   {"p = 1 mod 4", x[0], y[0], m[0], "#1f77b4", SVG_DOTS},
                   {"p = 3 mod 4", x[1], y[1], m[1], "#d62728", SVG_DOTS}};
    Chart c = {"Squares modulo the odd primes below 100", "p", "a", 0, 100, 0, 100, NULL, 0, 5};
    return svg_plot(fig_path("squares.svg"), &c, s, 3);
}

/* S11: pairs with (p / q) = 1; red when the mirror image is missing. */
static int pairs(void)
{
    static double x[2][900], y[2][900];
    int m[2] = {0};
    for (uint64_t p = 3; p < 120; p += 2) {
        for (uint64_t q = 3; q < 120; q += 2) {
            if (p != q && miller_rabin(p) && miller_rabin(q) && legendre(p, q) == 1) {
                int alone = legendre(q, p) != 1;
                x[alone][m[alone]] = (double)p;
                y[alone][m[alone]++] = (double)q;
            }
        }
    }
    fprintf(values, "| reciprocity | odd primes below 120 | %d symbols (p/q) = 1 with (q/p) = 1, %d with "
                    "(q/p) = -1 |\n", m[0], m[1]);
    const double d[2] = {0, 120};
    Series s[3] = {{"p = q", d, d, 2, "#bbbbbb", SVG_LINE},
                   {"(p/q) = (q/p) = 1", x[0], y[0], m[0], "#1f77b4", SVG_DOTS},
                   {"(p/q) = 1, (q/p) = -1", x[1], y[1], m[1], "#d62728", SVG_DOTS}};
    Chart c = {"Pairs of primes: p is a square modulo q", "p", "q", 0, 120, 0, 120, NULL, 0, 6};
    return svg_plot(fig_path("reciprocity.svg"), &c, s, 3);
}

/* S12: how many residues with symbol 1 are squares. */
static int jacobi_share(void)
{
    const char *color[3] = {"#1f77b4", "#2ca02c", "#d62728"};
    static const char *name[3] = {"one prime factor", "two prime factors", "three prime factors"};
    static double x[3][250], y[3][250];
    static char square[500];
    int m[3] = {0};
    for (int n = 3; n < 500; n += 2) {
        int rest = n, factors = 0, ones = 0, squares_found = 0, is_square = 0;
        for (int p = 3; rest > 1; p += 2) {
            factors += rest % p == 0;
            while (rest % p == 0) {
                rest /= p;
            }
        }
        for (int a = 0; a < n; a++) {
            square[a] = 0;
        }
        for (int a = 1; a < n; a++) {
            square[a * a % n] = 1;
            is_square |= a * a == n;
        }
        for (int a = 1; a < n; a++) {
            if (jacobi((uint64_t)a, (uint64_t)n) == 1) {
                ones++;
                squares_found += square[a];
            }
        }
        if (!is_square) {
            x[factors - 1][m[factors - 1]] = n;
            y[factors - 1][m[factors - 1]++] = (double)squares_found / ones;
        }
        if (n == 11 || n == 15 || n == 105) {
            fprintf(values, "| jacobi-share | n = %d | %d residues with symbol 1, %d of them squares |\n", n,
                    ones, squares_found);
        }
    }
    Series s[3];
    for (int k = 0; k < 3; k++) {
        s[k] = (Series){name[k], x[k], y[k], m[k], color[k], SVG_DOTS};
    }
    Chart c = {"Squares among the residues with Jacobi symbol 1", "n", "share of squares", 0, 500, 0, 1.25,
               NULL, 0, 5};
    return svg_plot(fig_path("jacobi-share.svg"), &c, s, 3);
}

int figs_reciprocity(void)
{
    return squares() | pairs() | jacobi_share();
}
