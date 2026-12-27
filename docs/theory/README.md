# Theory handbook

Why the program is correct, from the repository alone: every theorem the code relies on, each stated in Markdown **with a figure**, its assumptions, a proof outline or a reference, the place in the code that implements it, and the test that checks it numerically within a stated tolerance.

- Conventions: $\pi(x)$ is the number of primes $p \le x$ (here $\pi$ is never the circle constant unless written as a number); $\ln$ is the natural logarithm; $\mathrm{li}(x) = \mathrm{p.v.}\int_0^x \frac{\mathrm{d}t}{\ln t}$ is the logarithmic integral; $f \sim g$ means $f/g \to 1$.
- The tabulated values used by the checks are the prime counts $\pi(x)$ at the powers of ten from $x = 10$ to $x = 10^8$ and $\mathrm{li}(x) - \pi(x)$ rounded to the nearest integer at the same points, as found in the standard tables (for example the table of $\pi(x)$ in the article *Prime-counting function* of the English Wikipedia, or OEIS A006880).
- Figures and the numbers quoted in the text are produced by the code itself: `make theory-figs` rewrites [figures/](figures/) and [figures/values.md](figures/values.md).
- `make theory-check` fails when a statement has no figure, a link or figure is broken, a referenced function or test no longer exists, or a public function is missing from the tables below.

## Pages

1. [The prime number theorem](01-prime-number-theorem.md) — counting primes with a sieve, the logarithmic integral, the ratio $\pi(x)/\mathrm{li}(x) \to 1$ and explicit bounds
2. [Fermat's little theorem and the Miller–Rabin test](02-miller-rabin.md) — pseudoprimes, the number of liars, a primality test that is exact for 64-bit numbers
3. [The Chinese remainder theorem](03-chinese-remainder.md) — coprime moduli, moduli with a common factor
4. [Quadratic reciprocity](04-reciprocity.md) — squares modulo a prime, the law, the Jacobi symbol
5. [Finite fields](05-finite-fields.md) — a field for every prime power, primitive elements, the Frobenius map
6. [Burnside's lemma](06-burnside.md) — orbits and fixed points, necklaces and bracelets, colourings of the cube

## How the pieces depend on each other

```mermaid
flowchart TD
    S01["S01 pi(x) by the sieve of Eratosthenes"] --> S03["S03 pi(x)/li(x) -> 1 and pi(x) ln x / x -> 1"]
    S02["S02 li(x) by Ramanujan's series"] --> S03
    S01 --> S04["S04 explicit bounds at every prime up to 10^8"]
    S02 --> S04
    S05["S05 Fermat: a^(p-1) = 1 mod p"] --> S06["S06 the strong test: at most 1/4 of the bases lie"]
    S06 --> S07["S07 a few fixed bases decide every 64-bit number"]
    S08["S08 remainders by coprime moduli fix a number below the product"] --> S09["S09 general moduli: solvable when the remainders agree modulo every gcd"]
    S05 --> S10["S10 Euler: (a/p) = a^((p-1)/2) mod p"]
    S10 --> S11["S11 (p/q)(q/p) = -1 only when p and q are both 3 mod 4"]
    S11 --> S12["S12 the Jacobi symbol by the law, without factoring"]
    S08 --> S12
    S05 --> S13["S13 polynomials modulo an irreducible one: a field with p^n elements"]
    S13 --> S14["S14 the non-zero elements are the powers of one"]
    S14 --> S15["S15 x^(p^d) = x cuts out the subfields"]
    S16["S16 Burnside: orbits = mean number of fixed points"] --> S17["S17 necklaces and bracelets"]
    S16 --> S18["S18 colourings of the cube"]
    S05 -.-> S17
```

## Coverage: statement → page → figure → code → test

| ID | Statement | Page | Figure | Code | Test |
|---|---|---|---|---|---|
| S01 | The sieve of Eratosthenes leaves exactly the primes; it gives $\pi(x)$ equal to the tabulated counts at $x = 10, 100, \dots, 10^8$ | [1](01-prime-number-theorem.md) | `figures/staircase.svg` | `src/primes.c#sieve_init`, `src/primes.c#sieve_free`, `src/primes.c#is_prime`, `src/primes.c#next_prime`, `src/primes.c#prime_count` | `tests/test_primes.c#test_prime_counting_table` |
| S02 | $\mathrm{li}(x) = \gamma + \ln\ln x + \sqrt{x}\sum_{n \ge 1} \frac{(-1)^{n-1} (\ln x)^n}{n!\, 2^{n-1}} \sum_{k=0}^{\lfloor (n-1)/2 \rfloor} \frac{1}{2k+1}$ for $x > 1$ (Ramanujan); $\mathrm{li}$ vanishes at Soldner's constant $\mu = 1.4513692\ldots$ | [1](01-prime-number-theorem.md) | `figures/li.svg` | `src/primes.c#logarithmic_integral` | `tests/test_primes.c#test_logarithmic_integral` |
| S03 | Prime number theorem: $\pi(x) \sim \mathrm{li}(x) \sim x/\ln x$; on the powers of ten $\lvert 1 - \pi(x)/\mathrm{li}(x) \rvert$ falls at every step, to $1.3 \times 10^{-4}$ at $x = 10^8$, while $\pi(x)\ln x / x$ is still about 6 % above 1 | [1](01-prime-number-theorem.md) | `figures/ratio.svg` | `src/primes.c#prime_count`, `src/primes.c#logarithmic_integral` | `tests/test_primes.c#test_ratio_approaches_one` |
| S04 | Explicit bounds: $x/\ln x < \pi(x)$ for $x \ge 17$ and $\pi(x) < 1.25506\, x/\ln x$ for $x > 1$ (Rosser and Schoenfeld); $\pi(x) < \mathrm{li}(x)$ and, for $x \ge 2657$, $\mathrm{li}(x) - \pi(x) < \sqrt{x}\ln x / (8\pi)$ (Schoenfeld, under the Riemann hypothesis), all checked for every real $x \le 10^8$ | [1](01-prime-number-theorem.md) | `figures/bounds.svg` | `src/primes.c#next_prime`, `src/primes.c#prime_count`, `src/primes.c#logarithmic_integral` | `tests/test_primes.c#test_explicit_bounds` |
| S05 | $a^{p-1} \equiv 1 \pmod p$ for prime $p \nmid a$; pseudoprimes and Carmichael numbers show that the converse fails | [2](02-miller-rabin.md) | `figures/pseudoprimes.svg` | `src/miller.c#mod_mul`, `src/miller.c#mod_pow`, `src/miller.c#fermat_passes`, `src/miller.c#is_carmichael` | `tests/test_miller.c#test_modular_arithmetic`, `tests/test_miller.c#test_fermat_little_theorem`, `tests/test_miller.c#test_fermat_pseudoprimes_and_carmichael_numbers` |
| S06 | The number of bases for which an odd composite $n$ passes the strong test is given by Monier's formula and is at most $\varphi(n)/4$ for $n \ne 9$ | [2](02-miller-rabin.md) | `figures/liars.svg` | `src/miller.c#miller_rabin_passes`, `src/miller.c#strong_liars` | `tests/test_miller.c#test_number_of_strong_liars`, `tests/test_miller.c#test_miller_rabin_catches_carmichael_numbers` |
| S07 | The bases 2, 3, 5, 7 decide every $n < 3\,215\,031\,751$, the first twelve primes every $n < 2^{64}$ | [2](02-miller-rabin.md) | `figures/strong-bases.svg` | `src/miller.c#miller_rabin` | `tests/test_miller.c#test_miller_rabin_agrees_with_the_sieve`, `tests/test_miller.c#test_miller_rabin_beyond_the_sieve` |
| S08 | For pairwise coprime moduli every system $x \equiv r_i \pmod{m_i}$ has exactly one solution below $\prod m_i$ | [3](03-chinese-remainder.md) | `figures/crt-grid.svg` | `src/crt.c#mod_inverse`, `src/crt.c#crt_solve` | `tests/test_crt.c#test_inverse`, `tests/test_crt.c#test_residues_and_numbers_correspond_one_to_one`, `tests/test_crt.c#test_sun_zi`, `tests/test_crt.c#test_random_systems` |
| S09 | For any moduli there is a solution if and only if $r_i \equiv r_j \pmod{\gcd(m_i, m_j)}$, unique below the least common multiple | [3](03-chinese-remainder.md) | `figures/crt-share.svg` | `src/crt.c#crt_solve` | `tests/test_crt.c#test_moduli_with_a_common_factor`, `tests/test_crt.c#test_impossible_systems_are_reported` |
| S10 | $(a/p) \equiv a^{(p-1)/2} \pmod p$, and half of the non-zero residues are squares | [4](04-reciprocity.md) | `figures/squares.svg` | `src/reciprocity.c#legendre` | `tests/test_reciprocity.c#test_euler_criterion` |
| S11 | $(p/q)(q/p) = (-1)^{(p-1)(q-1)/4}$ for odd primes, with the supplements for $-1$ and 2 | [4](04-reciprocity.md) | `figures/reciprocity.svg` | `src/reciprocity.c#legendre` | `tests/test_reciprocity.c#test_law_of_quadratic_reciprocity`, `tests/test_reciprocity.c#test_supplementary_laws` |
| S12 | The Jacobi symbol follows the same laws; it is 1 for $\varphi(n)/2$ residues, of which only $\varphi(n)/2^r$ are squares | [4](04-reciprocity.md) | `figures/jacobi-share.svg` | `src/reciprocity.c#jacobi` | `tests/test_reciprocity.c#test_jacobi_symbol`, `tests/test_reciprocity.c#test_symbol_one_does_not_mean_square`, `tests/test_reciprocity.c#test_large_numbers` |
| S13 | Polynomials modulo an irreducible one of degree $n$ form a field with $p^n$ elements; there are $\frac1n\sum_{d \mid n}\mu(d)p^{n/d}$ such monic polynomials | [5](05-finite-fields.md) | `figures/irreducible.svg` | `src/field.c#poly_irreducible`, `src/field.c#gf_init`, `src/field.c#gf_add`, `src/field.c#gf_mul` | `tests/test_field.c#test_number_of_irreducible_polynomials`, `tests/test_field.c#test_field_axioms`, `tests/test_field.c#test_the_field_of_aes` |
| S14 | The non-zero elements of a finite field are the powers of a primitive element; $\varphi(d)$ elements have order $d$ | [5](05-finite-fields.md) | `figures/field-powers.svg` | `src/field.c#gf_order`, `src/field.c#gf_primitive` | `tests/test_field.c#test_primitive_element_generates_the_field`, `tests/test_field.c#test_number_of_elements_of_each_order` |
| S15 | $(a+b)^p = a^p + b^p$, and $x^{p^d} = x$ has $p^{\gcd(d,n)}$ solutions in the field with $p^n$ elements | [5](05-finite-fields.md) | `figures/frobenius.svg` | `src/field.c#gf_pow` | `tests/test_field.c#test_frobenius_map_and_subfields` |
| S16 | The number of orbits of a finite group is the mean number of fixed points; for colourings the mean of $k^{c(g)}$ | [6](06-burnside.md) | `figures/burnside-fixed.svg` | `src/burnside.c#group_generate`, `src/burnside.c#fixed_colourings`, `src/burnside.c#count_orbits` | `tests/test_burnside.c#test_generated_groups`, `tests/test_burnside.c#test_fixed_colourings_and_stabilisers` |
| S17 | There are $\frac1n\sum_{d \mid n}\varphi(d)k^{n/d}$ necklaces of $n$ beads in $k$ colours, with a similar formula for bracelets | [6](06-burnside.md) | `figures/necklaces.svg` | `src/burnside.c#necklaces`, `src/burnside.c#bracelets` | `tests/test_burnside.c#test_necklaces_against_enumeration`, `tests/test_burnside.c#test_necklaces_with_a_prime_number_of_beads` |
| S18 | The faces of a cube have $(k^6 + 3k^4 + 12k^3 + 8k^2)/24$ colourings up to rotation, with similar polynomials for edges and corners | [6](06-burnside.md) | `figures/cube.svg` | `src/burnside.c#cube_group`, `src/burnside.c#count_orbits` | `tests/test_burnside.c#test_colourings_of_the_cube` |

## Checks and tolerances

The sieve runs once up to $x = 10^8$. The tabulated values are written out in `tests/test_primes.c`; the logarithmic integral is computed there again, independently of `src/primes.c`, as $\mathrm{li}(2) + \int_{\ln 2}^{\ln x} \frac{e^s}{s}\,\mathrm{d}s$ by the composite three-point Gauss–Legendre rule on 20 000 cells, with $\mathrm{li}(2) = 1.0451637801174927848$.

| Test | What is compared | Tolerance |
|---|---|---|
| `test_prime_counting_table` | `is_prime` and `prime_count` against trial division for every $x \le 10^4$; $\pi(x)$ at $x = 10, 100, \dots, 10^8$ against 4, 25, 168, 1229, 9592, 78498, 664579, 5761455; `next_prime` of the largest prime below $x = 10^8$ | exact |
| `test_logarithmic_integral` | $\mathrm{li}(x)$ against the quadrature at $x = 2, 10, 100, \dots, 10^8$; $\mathrm{li}(\mu)$ against 0; $\mathrm{li}(x) - \pi(x)$ at the powers of ten against the tabulated 2, 5, 10, 17, 38, 130, 339, 754 | $1 \times 10^{-10}$ (relative); $1 \times 10^{-12}$ (absolute); within 0.5 |
| `test_ratio_approaches_one` | $\lvert 1 - \pi(x)/\mathrm{li}(x) \rvert$ at $x = 10, \dots, 10^8$ falls at every step; that distance at $x = 10^8$; $\pi(x)\ln x / x$ falls at every step from $x = 10^3$ and is above 1 | strictly; $\le 2 \times 10^{-4}$; strictly |
| `test_explicit_bounds` | at every prime $p \le 10^8$, the bounds of S04 at the ends of the interval between consecutive primes where they are tightest | strict inequalities |
| `test_modular_arithmetic` | 20 000 random products modulo numbers up to $2^{64}$ against the distributive law; powers against repeated products for moduli below 200 | exact |
| `test_fermat_little_theorem` | $a^{p-1}$ against 1 for all $1 \le a < p < 3000$ | exact |
| `test_fermat_pseudoprimes_and_carmichael_numbers` | counts below $10^3, \dots, 10^7$ against OEIS A055550, A055552, A055553; the first 16 Carmichael numbers | exact |
| `test_miller_rabin_catches_carmichael_numbers` | the 16 Carmichael numbers below $10^5$ are found composite; share of liars | exact; $\le 1/4$ |
| `test_number_of_strong_liars` | liars of every odd composite $n < 3000$ against Monier's formula and $\varphi(n)/4$ | exact; $n = 9$ alone may exceed the bound |
| `test_miller_rabin_agrees_with_the_sieve` | the test against the sieve for $0 \le n \le 10^7$ | exact |
| `test_miller_rabin_beyond_the_sieve` | known pseudoprimes to 4 and 9 bases, $2^{61} - 1$, $2^{64} - 59$ and the numbers above it | exact |
| `test_inverse` | $ab \bmod m$ against 1 for all moduli 2 to 400; the inverse of 2 modulo $2^{64} - 59$ | exact |
| `test_residues_and_numbers_correspond_one_to_one` | all 5544 residues modulo 7, 8, 9, 11 give different numbers with these remainders | exact |
| `test_sun_zi` | remainders 2, 3, 2 by 3, 5, 7 against 23 | exact |
| `test_random_systems` | 100 000 random systems with coprime moduli and periods up to $2^{64}$ against the known solution | exact |
| `test_moduli_with_a_common_factor` | all 90 000 systems with two moduli up to 24 against trying every $x$ | exact |
| `test_impossible_systems_are_reported` | a contradiction and a period above 64 bits are reported | exact |
| `test_euler_criterion` | $(a/p)$ for all $0 \le a < p < 1000$ against a list of squares | exact |
| `test_law_of_quadratic_reciprocity` | the law for the 753 378 pairs of odd primes below $10^4$ | exact |
| `test_supplementary_laws` | $(-1/p)$ and $(2/p)$ for the odd primes below $10^4$ against $p \bmod 4$ and $p \bmod 8$ | exact |
| `test_jacobi_symbol` | $(a/n)$ for odd $n < 1000$, $0 \le a < 2n$, against the product of Legendre symbols | exact |
| `test_symbol_one_does_not_mean_square` | squares and residues with symbol 1 for odd $n < 1000$ against $\varphi(n)/2^r$ and $\varphi(n)/2$ | exact |
| `test_large_numbers` | the law against Euler's criterion for 20 000 numbers modulo $2^{64} - 59$ | exact |
| `test_number_of_irreducible_polynomials` | counts for $p \le 11$, $p^n < 5000$ against Gauss's formula | exact |
| `test_field_axioms` | the axioms for all triples in 15 fields with up to 32 elements | exact |
| `test_the_field_of_aes` | polynomial (4.3) and products (4.6, 4.7) in the field with 256 elements against FIPS 197, and the inverse pair 53, ca | exact |
| `test_primitive_element_generates_the_field` | the powers of the primitive element in every field below 5000 elements | exact, each element once |
| `test_number_of_elements_of_each_order` | elements of every order in six fields against $\varphi(d)$ | exact |
| `test_frobenius_map_and_subfields` | $(a+b)^p$ for all pairs and the solutions of $x^{p^d} = x$ in five fields | exact |
| `test_generated_groups` | orders 5, 10 and 120 of three groups on five places; no element twice; a full table is reported | exact |
| `test_fixed_colourings_and_stabilisers` | fixed two-colourings of the cube against counting; orbit times stabiliser against 24 | exact |
| `test_necklaces_against_enumeration` | necklaces and bracelets for $k \le 5$, $k^n \le 100\,000$, $n \le 16$ against writing down all strings | exact |
| `test_necklaces_with_a_prime_number_of_beads` | $(k^p - k)/p + k$ for $p \le 13$, $k \le 9$ | exact |
| `test_colourings_of_the_cube` | faces, edges and corners for $k \le 9$ against the polynomials, and up to 600 000 colourings against writing them down | exact |

## Public functions that state no law

These are plumbing; they appear here so that the check can tell "not a law" from "forgotten".

| Function | What it is |
|---|---|
| `src/svg.c#svg_plot` | writes the line and point charts of this handbook (`make theory-figs`) |
