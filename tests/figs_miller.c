/* Figures and measured values of docs/theory/02-miller-rabin.md. */
#include "../src/miller.h"
#include "../src/primes.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

static PrimeSieve sieve;

/* S05: counts of primes and of the composite numbers that pass, at 8 points per decade. */
static int pseudoprimes(void)
{
    enum { K = 49 }; /* 10^1 to 10^7 */
    static double x[4][K], y[4][K];
    int m[4] = {0};
    long count[4] = {1, 0, 0, 0}; /* the prime 2 */
    int k = 0;
    long next = 10;
    for (long n = 3; k < K; n++) {
        if (n > next) {
            for (int j = 0; j < 4; j++) {
                if (count[j] > 0) {
                    x[j][m[j]] = 1 + k / 8.0;
                    y[j][m[j]++] = log10((double)count[j]);
                }
            }
            if (k % 8 == 0) {
                fprintf(values, "| pseudoprimes | x = %ld | %ld primes, %ld pseudoprimes, %ld strong, %ld "
                                "Carmichael |\n", next, count[0], count[1], count[2], count[3]);
            }
            k++;
            next = lround(pow(10, 1 + k / 8.0));
        }
        if (n % 2 == 1 && k < K) {
            if (is_prime(&sieve, n)) {
                count[0]++;
            } else if (fermat_passes((uint64_t)n, 2)) {
                count[1]++;
                count[2] += miller_rabin_passes((uint64_t)n, 2);
                count[3] += is_carmichael(n);
            }
        }
    }
    Series s[4] = {{"primes", x[0], y[0], m[0], "#555555", SVG_LINE},
                   {"pseudoprimes, base 2", x[1], y[1], m[1], "#d62728", SVG_LINE_DOTS},
                   {"strong pseudoprimes, base 2", x[2], y[2], m[2], "#1f77b4", SVG_LINE_DOTS},
                   {"Carmichael numbers", x[3], y[3], m[3], "#2ca02c", SVG_LINE_DOTS}};
    Chart c = {"Composite numbers that look prime", "log10 x", "log10 of the count", 1, 7, 0, 6, NULL, 0,
               6};
    return svg_plot(fig_path("pseudoprimes.svg"), &c, s, 4);
}

/* S06: the share of liars of every odd composite number from 15 to 3000. */
static int liars(void)
{
    static double x[1500], y[1500];
    const double ends[2] = {0, 3000}, bound[2] = {0.25, 0.25};
    int m = 0;
    for (long n = 15; n < 3000; n += 2) {
        if (is_prime(&sieve, n)) {
            continue;
        }
        long phi = n, rest = n;
        for (long p = 3; rest > 1; p += 2) {
            if (rest % p == 0) {
                phi -= phi / p;
                while (rest % p == 0) {
                    rest /= p;
                }
            }
        }
        long count = strong_liars(n);
        x[m] = n;
        y[m++] = (double)count / phi;
        if (4 * count == phi) {
            fprintf(values, "| liars | n = %ld | %ld liars, a quarter of phi(n) = %ld |\n", n, count, phi);
        }
    }
    Series s[2] = {{"Rabin's bound 1/4", ends, bound, 2, "#999999", SVG_LINE},
                   {"liars / phi(n)", x, y, m, "#1f77b4", SVG_DOTS}};
    Chart c = {"Share of bases for which a composite number passes", "n", "share", 0, 3000, 0, 0.3, NULL, 0,
               6};
    return svg_plot(fig_path("liars.svg"), &c, s, 2);
}

/* S07: the smallest odd composite number that passes for the first k prime bases (OEIS A014233). */
static int strong_bases(void)
{
    static const uint64_t base[3] = {2, 3, 5};
    const double published[12] = {2047,
                                  1373653,
                                  25326001,
                                  3215031751,
                                  2152302898747,
                                  3474749660383,
                                  341550071728321,
                                  341550071728321,
                                  3825123056546413051,
                                  3825123056546413051,
                                  3825123056546413051,
                                  318665857834031151167461.0};
    static double k[12], y[12], found[3];
    int have = 0;
    for (uint64_t n = 9; have < 3; n += 2) {
        while (have < 3) {
            int all = 1;
            for (int j = 0; j <= have && all; j++) {
                all = miller_rabin_passes(n, base[j]);
            }
            if (!all || miller_rabin(n)) {
                break;
            }
            fprintf(values, "| strong-bases | first %d prime bases | smallest composite that passes %llu |\n",
                    have + 1, (unsigned long long)n);
            found[have++] = log10((double)n);
        }
    }
    for (int i = 0; i < 12; i++) {
        k[i] = i + 1;
        y[i] = log10(published[i]);
    }
    const double ends[2] = {1, 12}, word[2] = {log10(18446744073709551616.0), log10(18446744073709551616.0)};
    Series s[3] = {{"2^64", ends, word, 2, "#999999", SVG_LINE},
                   {"published", k, y, 12, "#1f77b4", SVG_LINE},
                   {"found here", k, found, 3, "#d62728", SVG_DOTS}};
    Chart c = {"Smallest composite number that passes for k bases", "number k of prime bases", "log10 n", 1,
               12, 0, 25, NULL, 0, 11};
    return svg_plot(fig_path("strong-bases.svg"), &c, s, 3);
}

int figs_miller(void)
{
    if (sieve_init(&sieve, 10000100) != 0) {
        return -1;
    }
    int bad = pseudoprimes() | liars() | strong_bases();
    sieve_free(&sieve);
    return bad;
}
