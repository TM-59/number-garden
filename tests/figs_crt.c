/* Figures and measured values of docs/theory/03-chinese-remainder.md. */
#include "../src/crt.h"
#include "../src/svg.h"
#include "figs.h"

#include <stdio.h>

/* S08: where 0..62 land modulo 7 and 9, solved for from the residues. */
static int grid(void)
{
    enum { A = 7, B = 9, M = A * B, SHOWN = 21 };
    static double x[M], y[M], px[4][SHOWN], py[4][SHOWN];
    int place[M], filled = 0, piece = 0, count[4] = {0};
    for (int i = 0; i < M; i++) {
        place[i] = -1;
    }
    for (int i = 0; i < M; i++) {
        uint64_t r[2] = {(uint64_t)(i % A), (uint64_t)(i / A)}, m[2] = {A, B}, n, period;
        if (crt_solve(r, m, 2, &n, &period) != 0 || n >= M || place[n] >= 0) {
            return -1;
        }
        place[n] = i;
        filled++;
    }
    for (int n = 0; n < M; n++) {
        x[n] = place[n] % A;
        y[n] = place[n] / A;
    }
    for (int n = 0; n < SHOWN; n++) { /* a new piece of the line at every wrap */
        if (n > 0 && (x[n] < x[n - 1] || y[n] < y[n - 1])) {
            piece++;
        }
        if (piece > 3) {
            break;
        }
        px[piece][count[piece]] = x[n];
        py[piece][count[piece]++] = y[n];
    }
    fprintf(values, "| crt-grid | residues modulo 7 and 9 | %d of 63 places filled, once each |\n", filled);
    Series s[5] = {{"x = 0 to 62", x, y, M, "#aaaaaa", SVG_DOTS},
                   {"x = 0 to 6", px[0], py[0], count[0], "#d62728", SVG_LINE_DOTS},
                   {"x = 7, 8", px[1], py[1], count[1], "#1f77b4", SVG_LINE_DOTS},
                   {"x = 9 to 13", px[2], py[2], count[2], "#2ca02c", SVG_LINE_DOTS},
                   {"x = 14 to 17", px[3], py[3], count[3], "#ff7f0e", SVG_LINE_DOTS}};
    Chart c = {"Remainders of x by 7 and 9", "x mod 7", "x mod 9", -1, 9, -1, 9, NULL, 0, 10};
    return svg_plot(fig_path("crt-grid.svg"), &c, s, 5);
}

/* S09: the share of the systems modulo 12 and m that have a solution. */
static int share(void)
{
    enum { A = 12, TOP = 36 };
    static double x[TOP], y[TOP], want[TOP];
    for (int m = 1; m <= TOP; m++) {
        int solvable = 0, g = m;
        for (int i = 0; i < A * m; i++) {
            uint64_t r[2] = {(uint64_t)(i % A), (uint64_t)(i / A)}, mod[2] = {A, (uint64_t)m}, n, period;
            solvable += crt_solve(r, mod, 2, &n, &period) == 0;
        }
        while (A % g != 0 || m % g != 0) {
            g--;
        }
        x[m - 1] = m;
        y[m - 1] = (double)solvable / (A * m);
        want[m - 1] = 1.0 / g;
        if (m % 6 == 0 || m == 7 || m == 8 || m == 9) {
            fprintf(values, "| crt-share | moduli 12 and %d | %d of %d systems solvable, gcd %d |\n", m,
                    solvable, A * m, g);
        }
    }
    Series s[2] = {{"1 / gcd(12, m)", x, want, TOP, "#aaaaaa", SVG_LINE},
                   {"counted", x, y, TOP, "#1f77b4", SVG_DOTS}};
    Chart c = {"Share of solvable systems modulo 12 and m", "m", "share", 0, TOP, 0, 1.1, NULL, 0, 6};
    return svg_plot(fig_path("crt-share.svg"), &c, s, 2);
}

int figs_crt(void)
{
    return grid() | share();
}
