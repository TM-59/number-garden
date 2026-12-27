/* Figures and measured values of docs/theory/06-burnside.md. */
#include "../src/burnside.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

/* Count the colourings that are the smallest among their images; no formula is used. */
static long enumerate(const int *elements, int order, int n, int k)
{
    long orbits = 0, size = lround(pow(k, n));
    for (long c = 0; c < size; c++) {
        int color[GROUP_PLACES], smallest = 1;
        long rest = c;
        for (int i = 0; i < n; i++, rest /= k) {
            color[i] = (int)(rest % k);
        }
        for (int e = 0; e < order && smallest; e++) {
            long image = 0; /* place i of the image comes from place elements[e][i] */
            for (int i = n - 1; i >= 0; i--) {
                image = image * k + color[elements[e * n + i]];
            }
            smallest = image >= c;
        }
        orbits += smallest;
    }
    return orbits;
}

/* S16: strings of 12 beads left as they are by a turn. */
static int fixed(void)
{
    enum { N = 12 };
    const int turn[N] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0};
    static int g[N * N];
    static double x[N + 1], y[N + 1], mean[N + 1];
    int order = group_generate(turn, 1, N, g, N);
    for (int j = 0; j <= N; j++) {
        long kept = fixed_colourings(g + j % N * N, N, 2);
        x[j] = j;
        y[j] = log2((double)kept);
        mean[j] = log2((double)count_orbits(g, order, N, 2));
        if (j < N) {
            fprintf(values, "| burnside-fixed | turn by %d of 12 | %ld of 4096 strings unchanged |\n", j,
                    kept);
        }
    }
    Series s[2] = {{"mean of all turns: 352 necklaces", x, mean, N + 1, "#d62728", SVG_LINE},
                   {"strings unchanged", x, y, N + 1, "#1f77b4", SVG_DOTS}};
    Chart c = {"Strings of 12 beads in two colours unchanged by a turn", "turn by j places",
               "log2 of the number", 0, N, 0, 12, NULL, 0, 6};
    return count_orbits(g, order, N, 2) != 352 || svg_plot(fig_path("burnside-fixed.svg"), &c, s, 2);
}

/* S17: necklaces and bracelets by formula and by enumeration. */
static int ring(void)
{
    enum { TOP = 16 };
    static const int most[2] = {16, 10};
    static const char *name[4] = {"necklaces, k = 2", "bracelets, k = 2", "necklaces, k = 3",
                                  "bracelets, k = 3"};
    const char *color[4] = {"#1f77b4", "#9ecae1", "#d62728", "#ff9896"};
    static int g[2 * TOP * TOP];
    static double x[TOP], formula[4][TOP], counted[4][TOP];
    Series s[8];
    for (int k = 2; k <= 3; k++) {
        for (int n = 1; n <= TOP; n++) {
            int row = 2 * (k - 2);
            x[n - 1] = n;
            formula[row][n - 1] = log10((double)necklaces(n, k));
            formula[row + 1][n - 1] = log10((double)bracelets(n, k));
            if (n > most[k - 2]) {
                continue;
            }
            for (int j = 0; j < n; j++) {
                for (int i = 0; i < n; i++) {
                    g[j * n + i] = (i + j) % n;
                    g[(n + j) * n + i] = (2 * n - 1 - i + j) % n;
                }
            }
            long turned = enumerate(g, n, n, k), flipped = enumerate(g, 2 * n, n, k);
            counted[row][n - 1] = log10((double)turned);
            counted[row + 1][n - 1] = log10((double)flipped);
            if (n >= most[k - 2] - 1 || n == 6) {
                fprintf(values, "| necklaces | n = %d, k = %d | %ld necklaces, %ld bracelets counted; "
                                "formulas %ld, %ld |\n",
                        n, k, turned, flipped, necklaces(n, k), bracelets(n, k));
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        s[i] = (Series){name[i], x, formula[i], TOP, color[i], SVG_LINE};
        s[i + 4] = (Series){"counted", x, counted[i], most[i / 2], color[i], SVG_DOTS};
    }
    Chart c = {"Necklaces and bracelets of n beads", "n", "log10 of the number", 0, 16, 0, 8, NULL, 0, 8};
    return svg_plot(fig_path("necklaces.svg"), &c, s, 8);
}

/* S18: the colourings of the cube. */
static int cube(void)
{
    enum { TOP = 8 };
    static const char *name[3] = {"6 faces", "12 edges", "8 corners"};
    static const int most[3] = {8, 3, 5};
    const char *color[3] = {"#d62728", "#1f77b4", "#2ca02c"};
    static double x[TOP], formula[3][TOP], counted[3][TOP];
    static int g[24 * 12];
    Series s[6];
    for (int kind = 1; kind <= 3; kind++) {
        int n, i = kind - 1, order = cube_group(kind, g, &n);
        for (int k = 1; k <= TOP; k++) {
            long want = count_orbits(g, order, n, k);
            x[k - 1] = k;
            formula[i][k - 1] = log10((double)want);
            if (k <= most[i]) {
                long got = enumerate(g, order, n, k);
                counted[i][k - 1] = log10((double)got);
                if (k == 2 || k == 3) {
                    fprintf(values, "| cube | %s, k = %d | %ld counted, %ld by the lemma |\n", name[i], k,
                            got, want);
                }
            }
        }
        s[i] = (Series){name[i], x, formula[i], TOP, color[i], SVG_LINE};
        s[i + 3] = (Series){"counted", x, counted[i], most[i], color[i], SVG_DOTS};
    }
    Chart c = {"Colourings of the cube up to rotation", "colours k", "log10 of the number", 1, TOP, 0, 10,
               NULL, 0, 7};
    return svg_plot(fig_path("cube.svg"), &c, s, 6);
}

int figs_burnside(void)
{
    return fixed() | ring() | cube();
}
