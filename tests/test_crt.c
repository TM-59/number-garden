/* The Chinese remainder theorem against theory: docs/theory/03-chinese-remainder.md (S08, S09).
 * The solutions are known beforehand or found by trying every number; nothing of src/crt.c is used to
 * check itself. */
#include "../src/crt.h"
#include "check.h"

static uint64_t splitmix64(uint64_t *x)
{
    uint64_t z = (*x += 0x9e3779b97f4a7c15u);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9u;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebu;
    return z ^ (z >> 31);
}

static uint64_t gcd(uint64_t a, uint64_t b)
{
    while (b) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

/* S08: a times its inverse is 1, and there is an inverse exactly when gcd(a, m) = 1. */
static void test_inverse(void)
{
    long wrong = 0, inverses = 0;
    for (uint64_t m = 2; m <= 400; m++) {
        for (uint64_t a = 0; a < m; a++) {
            uint64_t b = mod_inverse(a, m);
            if (gcd(a, m) == 1) {
                wrong += b >= m || a * b % m != 1;
                inverses++;
            } else {
                wrong += b != 0;
            }
        }
    }
    printf("  %ld inverses for the moduli 2 to 400\n", inverses);
    CHECK(wrong == 0);
    CHECK(mod_inverse(2, 18446744073709551557u) == 9223372036854775779u);
}

/* S08: x -> (x mod 7, x mod 8, x mod 9, x mod 11) is one to one from 0..5543 onto all residues. */
static void test_residues_and_numbers_correspond_one_to_one(void)
{
    const uint64_t m[4] = {7, 8, 9, 11};
    static int hit[5544];
    long solved = 0, twice = 0;
    for (uint64_t c = 0; c < 5544; c++) {
        uint64_t r[4] = {c % 7, c / 7 % 8, c / 56 % 9, c / 504}, x, period;
        if (crt_solve(r, m, 4, &x, &period) == 0 && period == 5544 && x < period && x % 7 == r[0] &&
            x % 8 == r[1] && x % 9 == r[2] && x % 11 == r[3]) {
            solved++;
            twice += hit[x]++;
        }
    }
    CHECK(solved == 5544);
    CHECK(solved == 5544 && twice == 0);
}

/* S08: Sun Zi's problem: 2 left by threes, 3 by fives, 2 by sevens. */
static void test_sun_zi(void)
{
    const uint64_t r[3] = {2, 3, 2}, m[3] = {3, 5, 7};
    uint64_t x, period;
    CHECK(crt_solve(r, m, 3, &x, &period) == 0 && x == 23 && period == 105);
}

/* S08: 100 000 random systems with a known solution, two to eight coprime moduli, period < 2^64. */
static void test_random_systems(void)
{
    enum { SYSTEMS = 100000 };
    uint64_t seed = 3, largest = 0;
    long solved = 0, moduli = 0;
    for (int s = 0; s < SYSTEMS; s++) {
        int k = 2 + (int)(splitmix64(&seed) % 7), n = 0;
        uint64_t m[8], r[8], product = 1, x, period;
        while (n < k) {
            uint64_t c = 2 + (splitmix64(&seed) >> (64 - 64 / k)); /* about 64 / k bits */
            if (c > UINT64_MAX / product) {
                break; /* full: solve with the moduli found so far */
            }
            if (gcd(c, product) == 1) {
                m[n++] = c;
                product *= c;
            }
        }
        uint64_t want = splitmix64(&seed) % product;
        for (int i = 0; i < n; i++) {
            r[i] = want % m[i];
        }
        solved += crt_solve(r, m, n, &x, &period) == 0 && x == want && period == product;
        largest = product > largest ? product : largest;
        moduli += n;
    }
    printf("  %ld of %d systems solved, %.2f moduli on average, largest period %.3e\n", solved, SYSTEMS,
           (double)moduli / SYSTEMS, (double)largest);
    CHECK(largest > UINT64_MAX / 2);
    CHECK(solved == SYSTEMS);
}

/* S09: every system of two congruences with moduli up to 24, against trying every x. */
static void test_moduli_with_a_common_factor(void)
{
    long wrong = 0, systems = 0, solvable = 0, expected = 0;
    for (uint64_t a = 1; a <= 24; a++) {
        for (uint64_t b = 1; b <= 24; b++) {
            uint64_t lcm = a / gcd(a, b) * b;
            expected += (long)lcm;
            for (uint64_t c = 0; c < a * b; c++) {
                uint64_t r[2] = {c % a, c / a}, m[2] = {a, b}, x = 0, period = 0, first = r[0];
                while (first < lcm && first % b != r[1]) {
                    first += a;
                }
                int status = crt_solve(r, m, 2, &x, &period);
                systems++;
                solvable += status == 0;
                wrong += first < lcm ? status != 0 || x != first || period != lcm : status != 1;
                wrong += (first < lcm) != (r[0] % gcd(a, b) == r[1] % gcd(a, b));
            }
        }
    }
    printf("  %ld systems, %ld solvable\n", systems, solvable);
    CHECK(wrong == 0);
    CHECK(solvable == expected);
}

/* S09: systems that have no solution, or one that needs more than 64 bits. */
static void test_impossible_systems_are_reported(void)
{
    const uint64_t big = 4294967296u; /* 2^32 */
    uint64_t x, period;
    const uint64_t r1[3] = {1, 2, 0}, m1[3] = {4, 9, 6};
    CHECK(crt_solve(r1, m1, 3, &x, &period) == 1);
    const uint64_t r2[2] = {5, 6}, m2[2] = {big, big - 1};
    CHECK(crt_solve(r2, m2, 2, &x, &period) == 0 && x % big == 5 && x % (big - 1) == 6);
    const uint64_t r3[3] = {5, 6, 1}, m3[3] = {big, big - 1, 7};
    CHECK(crt_solve(r3, m3, 3, &x, &period) == -1);
}

int main(void)
{
    RUN(test_inverse);
    RUN(test_residues_and_numbers_correspond_one_to_one);
    RUN(test_sun_zi);
    RUN(test_random_systems);
    RUN(test_moduli_with_a_common_factor);
    RUN(test_impossible_systems_are_reported);
    CHECK_DONE();
}
