/* Figures and measured values of docs/theory/05-finite-fields.md. */
#include "../src/field.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

/* S13: irreducible polynomials, counted and by Gauss's formula. */
static int irreducible(void)
{
    enum { TOP = 14 };
    static const int prime[3] = {2, 3, 5}, top[3] = {14, 9, 6};
    static const int mu[TOP + 1] = {0, 1, -1, -1, 0, -1, 1, -1, 0, 0, 1, -1, 0, -1, 1};
    static const char *line[3] = {"Gauss, p = 2", "Gauss, p = 3", "Gauss, p = 5"};
    static const char *dots[3] = {"counted, p = 2", "counted, p = 3", "counted, p = 5"};
    const char *color[3] = {"#1f77b4", "#2ca02c", "#d62728"};
    static double x[TOP], found[3][TOP], want[3][TOP];
    Series s[6];
    for (int i = 0; i < 3; i++) {
        for (int n = 1; n <= top[i]; n++) {
            long count = 0;
            double sum = 0, size = pow(prime[i], n);
            for (long c = 0; c < lround(size); c++) {
                count += poly_irreducible(prime[i], n, c);
            }
            for (int d = 1; d <= n; d++) {
                sum += n % d == 0 ? mu[d] * pow(prime[i], (double)n / d) : 0;
            }
            x[n - 1] = n;
            found[i][n - 1] = log10((double)count);
            want[i][n - 1] = log10(sum / n);
            if (n >= top[i] - 1) {
                fprintf(values, "| irreducible | p = %d, n = %d | %ld of %.0f polynomials, formula %.0f |\n",
                        prime[i], n, count, size, sum / n);
            }
        }
        s[i] = (Series){line[i], x, want[i], top[i], color[i], SVG_LINE};
        s[i + 3] = (Series){dots[i], x, found[i], top[i], color[i], SVG_DOTS};
    }
    Chart c = {"Monic irreducible polynomials of degree n", "n", "log10 of the number", 0, 14, 0, 4, NULL, 0,
               7};
    return svg_plot(fig_path("irreducible.svg"), &c, s, 6);
}

/* S14: powers in the field with 256 elements. */
static int powers(void)
{
    static double k[255], full[255], part[255];
    Field f;
    if (gf_init(&f, 2, 8) != 0) {
        return -1;
    }
    long g = gf_primitive(&f), h = gf_pow(&f, g, 17), x = 1, y = 1;
    for (int i = 0; i < 255; i++) {
        k[i] = i;
        full[i] = (double)x;
        part[i] = (double)y;
        x = gf_mul(&f, x, g);
        y = gf_mul(&f, y, h);
    }
    fprintf(values, "| field-powers | 256 elements | primitive element %ld of order %ld; its 17th power %ld "
                    "of order %ld |\n", g, gf_order(&f, g), h, gf_order(&f, h));
    Series s[2] = {{"primitive element", k, full, 255, "#1f77b4", SVG_DOTS},
                   {"element of order 15", k, part, 255, "#d62728", SVG_DOTS}};
    Chart c = {"Powers in the field with 256 elements", "exponent k", "power, written as a number", 0, 255,
               0, 255, NULL, 0, 5};
    return svg_plot(fig_path("field-powers.svg"), &c, s, 2);
}

/* S15: solutions of x^(2^d) = x in the field with 2^12 elements. */
static int frobenius(void)
{
    enum { N = 12, TOP = 24 };
    static double x[TOP], y[TOP], want[TOP];
    Field f;
    if (gf_init(&f, 2, N) != 0) {
        return -1;
    }
    for (int d = 1; d <= TOP; d++) {
        long fixed = 0;
        int g = d;
        for (long a = 0; a < f.q; a++) {
            fixed += gf_pow(&f, a, 1L << d) == a;
        }
        while (d % g != 0 || N % g != 0) {
            g--;
        }
        x[d - 1] = d;
        y[d - 1] = log2((double)fixed);
        want[d - 1] = g;
        if (d <= N) {
            fprintf(values, "| frobenius | 4096 elements, d = %d | %ld solutions |\n", d, fixed);
        }
    }
    Series s[2] = {{"gcd(d, 12)", x, want, TOP, "#aaaaaa", SVG_LINE},
                   {"counted", x, y, TOP, "#1f77b4", SVG_DOTS}};
    Chart c = {"Solutions of x^(2^d) = x in the field with 4096 elements", "d", "log2 of the number", 0, 24,
               0, 13.5, NULL, 0, 6};
    return svg_plot(fig_path("frobenius.svg"), &c, s, 2);
}

int figs_field(void)
{
    return irreducible() | powers() | frobenius();
}
