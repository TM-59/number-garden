/* Regenerates the figures of docs/theory and the measured values quoted there:
 *   ./theory_figs docs/theory/figures
 * The figures of page 1 are here; each further model has its own tests/figs_<model>.c.
 * Every value is computed by the models in src; nothing is drawn by hand. */
#include "../src/primes.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI 3.14159265358979323846
#define LIMIT 100000000L
#define SOLDNER 1.4513692348833810503

static PrimeSieve sieve;
static char dir[512];
FILE *values;

const char *fig_path(const char *name)
{
    static char buf[600];
    snprintf(buf, sizeof buf, "%s/%s", dir, name);
    return buf;
}

/* The staircase pi(x) for 0 <= x <= top as a polyline: a vertical step at every prime. */
static int staircase_points(long top, double *x, double *y)
{
    int k = 0;
    x[k] = 0;
    y[k++] = 0;
    for (long n = 2; n <= top; n++) {
        if (is_prime(&sieve, n)) {
            x[k] = (double)n;
            y[k++] = (double)prime_count(&sieve, n - 1);
            x[k] = (double)n;
            y[k++] = (double)prime_count(&sieve, n);
        }
    }
    x[k] = (double)top;
    y[k++] = (double)prime_count(&sieve, top);
    return k;
}

/* S01: pi(x) for x <= 100 with li(x) and x / ln x. */
static int staircase(void)
{
    enum { M = 197 };
    static double sx[64], sy[64], x[M], li[M], xl[M];
    int k = staircase_points(100, sx, sy);
    for (int i = 0; i < M; i++) {
        x[i] = 2 + 98.0 * i / (M - 1);
        li[i] = logarithmic_integral(x[i]);
        xl[i] = x[i] / log(x[i]);
    }
    Series s[3] = {{"pi(x)", sx, sy, k, "#222222", SVG_LINE},
                   {"li(x)", x, li, M, "#1f77b4", SVG_LINE},
                   {"x / ln x", x, xl, M, "#d62728", SVG_LINE}};
    Chart c = {"The prime-counting function up to 100", "x", "count", 0, 100, 0, 32, NULL, 0, 5};
    return svg_plot(fig_path("staircase.svg"), &c, s, 3);
}

/* S02: li(x) on (1, 20] with its zero at Soldner's constant, and the staircase. */
static int li_figure(void)
{
    enum { M = 400 };
    static double sx[64], sy[64], x[M], li[M];
    int k = staircase_points(20, sx, sy);
    for (int i = 0; i < M; i++) {
        x[i] = 1 + pow(10, -2.5 + log10(19.0 / pow(10, -2.5)) * i / (M - 1));
        li[i] = logarithmic_integral(x[i]);
    }
    fprintf(values, "| li | x = %.16f (Soldner) | li = %.3e |\n", SOLDNER,
            logarithmic_integral(SOLDNER));
    fprintf(values, "| li | x = 2 | li = %.16f |\n", logarithmic_integral(2.0));
    Series s[2] = {{"li(x)", x, li, M, "#1f77b4", SVG_LINE}, {"pi(x)", sx, sy, k, "#222222", SVG_LINE}};
    Chart c = {"The logarithmic integral near x = 1", "x", "value", 1, 20, -3, 10,
               "li = 0 at Soldner's constant", SOLDNER, 19};
    return svg_plot(fig_path("li.svg"), &c, s, 2);
}

/* S03: pi(x) / li(x) and pi(x) ln x / x against log10 x for 10 <= x <= 10^8. */
static int ratio(void)
{
    enum { M = 351 };
    static double lx[M], r1[M], r2[M], one[2] = {1, 1}, ends[2] = {1, 8};
    for (int i = 0; i < M; i++) {
        lx[i] = 1 + 7.0 * i / (M - 1);
        long x = (long)floor(pow(10, lx[i]) + 0.5);
        double n = (double)prime_count(&sieve, x);
        r1[i] = n / logarithmic_integral((double)x);
        r2[i] = n * log((double)x) / (double)x;
    }
    for (int k = 1; k <= 8; k++) {
        long x = (long)floor(pow(10, k) + 0.5);
        double n = (double)prime_count(&sieve, x), li = logarithmic_integral((double)x);
        fprintf(values,
                "| ratio | x = 10^%d | pi = %ld, li = %.4f, li - pi = %.4f, pi / li = %.9f, "
                "pi ln x / x = %.9f |\n",
                k, (long)n, li, li - n, n / li, n * log((double)x) / (double)x);
    }
    Series s[3] = {{"1", ends, one, 2, "#888888", SVG_LINE},
                   {"pi(x) / li(x)", lx, r1, M, "#1f77b4", SVG_LINE},
                   {"pi(x) ln x / x", lx, r2, M, "#d62728", SVG_LINE}};
    Chart c = {"The two ratios of the prime number theorem", "log10 x", "ratio", 1, 8, 0.6, 1.25,
               NULL, 0, 7};
    return svg_plot(fig_path("ratio.svg"), &c, s, 3);
}

/* S04: log10 (li(x) - pi(x)) and log10 of Schoenfeld's bound; the tightest margins of S04. */
static int bounds(void)
{
    enum { M = 301 };
    static double lx[M], gap[M], bound[M];
    for (int i = 0; i < M; i++) {
        lx[i] = log10(2700.0) + (8 - log10(2700.0)) * i / (M - 1);
        long x = (long)floor(pow(10, lx[i]) + 0.5);
        double xd = (double)x;
        gap[i] = log10(logarithmic_integral(xd) - (double)prime_count(&sieve, x));
        bound[i] = log10(sqrt(xd) * log(xd) / (8 * PI));
    }
    /* The largest pi(p) ln p / p, the smallest (n - 1) ln p / p from p = 19 and the largest
     * (li(p) - (n - 1)) / bound from the prime after 2657, over all primes p <= 10^8. */
    double up = 0, low = 1e9, sch = 0, gap_min = 1e9;
    long at_up = 0, at_low = 0, at_sch = 0, at_gap = 0, n = 0;
    for (long p = next_prime(&sieve, 1); p > 0; p = next_prime(&sieve, p)) {
        n++;
        double x = (double)p, lp = log(x), li = logarithmic_integral(x);
        if (n * lp / x > up) {
            up = n * lp / x;
            at_up = p;
        }
        if (p >= 19 && (n - 1) * lp / x < low) {
            low = (n - 1) * lp / x;
            at_low = p;
        }
        if (li - n < gap_min) {
            gap_min = li - n;
            at_gap = p;
        }
        if (p > 2657 && (li - (n - 1)) / (sqrt(x) * lp / (8 * PI)) > sch) {
            sch = (li - (n - 1)) / (sqrt(x) * lp / (8 * PI));
            at_sch = p;
        }
    }
    fprintf(values, "| bounds | largest pi(p) ln p / p over all primes | %.9f at p = %ld (bound 1.25506) |\n",
            up, at_up);
    fprintf(values, "| bounds | smallest (pi(p) - 1) ln p / p over primes p >= 19 | %.9f at p = %ld (bound 1) |\n",
            low, at_low);
    fprintf(values, "| bounds | smallest li(p) - pi(p) over all primes | %.6f at p = %ld (bound 0) |\n",
            gap_min, at_gap);
    fprintf(values,
            "| bounds | largest (li(p) - pi(p) + 1) / (sqrt(p) ln p / (8 pi)) over primes p > 2657 | "
            "%.6f at p = %ld (bound 1) |\n",
            sch, at_sch);
    Series s[2] = {{"Schoenfeld's bound", lx, bound, M, "#d62728", SVG_LINE},
                   {"li(x) - pi(x)", lx, gap, M, "#1f77b4", SVG_LINE}};
    Chart c = {"The gap between li(x) and pi(x) against Schoenfeld's bound", "log10 x",
               "log10 of the gap", 3, 8, 0, 4.2, NULL, 0, 5};
    return svg_plot(fig_path("bounds.svg"), &c, s, 2);
}

int main(int argc, char **argv)
{
    if (argc != 2 || strlen(argv[1]) >= sizeof dir) {
        fprintf(stderr, "usage: %s <output directory>\n", argv[0]);
        return 2;
    }
    strcpy(dir, argv[1]);
    if (sieve_init(&sieve, LIMIT) != 0) {
        fprintf(stderr, "theory_figs: could not allocate the sieve\n");
        return 1;
    }
    values = fopen(fig_path("values.md"), "w");
    if (!values) {
        perror("values.md");
        return 1;
    }
    fprintf(values, "# Measured values\n\nWritten by `make theory-figs` (tests/theory_figs.c); "
                    "do not edit by hand.\n\nPrimes counted by the sieve up to 10^8; li(x) by "
                    "Ramanujan's series.\n\n| Figure | Point | Value |\n|---|---|---|\n");
    int bad = staircase() | li_figure() | ratio() | bounds() | figs_miller() | figs_crt() | figs_reciprocity() | figs_field() | figs_burnside();
    sieve_free(&sieve);
    if (fclose(values) != 0 || bad) {
        fprintf(stderr, "theory_figs: could not write every figure\n");
        return 1;
    }
    return 0;
}
