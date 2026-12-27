# 2. Fermat's little theorem and the Miller–Rabin test

Is a number with twenty digits prime? Trying divisors takes billions of steps; raising a few small numbers to a power takes microseconds. This page follows the idea from Fermat's theorem, through the composite numbers that fool it, to a test that is exact for every 64-bit number. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S05 — Fermat's little theorem

**Statement.** If $p$ is prime and $p \nmid a$, then

$$a^{p-1} \equiv 1 \pmod p .$$

The converse is false. A composite $n$ with $2^{n-1} \equiv 1 \pmod n$ is a pseudoprime to base 2. A composite $n$ for which this holds with every base prime to $n$ is a Carmichael number; these are the squarefree composite $n$ with $p - 1 \mid n - 1$ for every prime $p \mid n$ (Korselt). The smallest is $561 = 3 \cdot 11 \cdot 17$.

![Composite numbers that pass](figures/pseudoprimes.svg)

*Figure: $\log_{10}$ of the number of primes, base-2 pseudoprimes, base-2 strong pseudoprimes and Carmichael numbers up to $x$, against $\log_{10} x$. Up to $10^7$ there are 664 579 primes, but only 750 composite numbers fool Fermat's test with base 2.*

**Assumptions and where they break.** $p \nmid a$: otherwise the power is 0. The test proves that a number is composite, never that it is prime.

**Proof outline.** Multiplication by $a$ permutes the non-zero residues, so $\prod_k (ak) \equiv \prod_k k$, and the common factor $(p-1)!$ can be cancelled. For Korselt's criterion use the Chinese remainder theorem and a primitive root modulo each $p$. See Hardy and Wright, theorem 71, and Crandall and Pomerance, section 3.4.

**Code.** `mod_mul` in `src/miller.c` multiplies through 128 bits, `mod_pow` squares repeatedly, `fermat_passes` is the test, `is_carmichael` applies Korselt's criterion.

**Numerical check.** All checks are exact. `test_modular_arithmetic`: products of numbers up to $2^{64}$ obey the distributive law and $(m-a)(m-b) \equiv ab$; powers equal repeated products for every modulus below 200. `test_fermat_little_theorem`: the congruence for every base below every prime $p < 3000$. `test_fermat_pseudoprimes_and_carmichael_numbers`: the counts of pseudoprimes, strong pseudoprimes and Carmichael numbers below $10^3, \dots, 10^7$ equal the published ones (OEIS A055550, A055552, A055553), and the first 16 Carmichael numbers are those of A002997.

## S06 — The strong test has few liars

**Statement.** Write $n - 1 = 2^s d$ with $d$ odd. An odd prime $n$ satisfies, for every $a$ it does not divide,

$$a^d \equiv 1 \quad\text{or}\quad a^{2^i d} \equiv -1 \pmod n \text{ for some } 0 \le i < s .$$

For an odd composite $n$ with the distinct prime factors $p_1, \dots, p_r$, $p_j - 1 = 2^{s_j}d_j$, the number of bases $1 \le a < n$ that satisfy it (the liars) is (Monier)

$$L(n) = \Big(1 + \sum_{i=0}^{\min_j s_j - 1} 2^{ir}\Big)\prod_{j=1}^{r} \gcd(d, d_j), \qquad L(n) \le \tfrac14\varphi(n) \text{ for } n \ne 9 .$$

So no composite number passes for all bases, and Carmichael numbers lose their cover.

![Share of liars](figures/liars.svg)

*Figure: $L(n)/\varphi(n)$ for the odd composite numbers $9 < n < 3000$, with Rabin's bound $1/4$ (grey). Most numbers have hardly any liars.*

**Assumptions and where they break.** $n = 9$ has the two liars 1 and 8 among $\varphi(9) = 6$. The bound is about random bases; for a fixed base there are always composite numbers that pass, such as 2047 for base 2.

**Proof outline.** In a field $x^2 = 1$ has only the roots $\pm1$, so going back from $a^{n-1} = 1$ by square roots one meets $-1$ or ends at $a^d = 1$. For the count, solve $x^m \equiv \pm1$ modulo each prime power and combine by the Chinese remainder theorem. See Rabin (1980), Monier (1980) and Crandall and Pomerance, theorem 3.5.4.

**Code.** `miller_rabin_passes` is one round; `strong_liars` counts by trying every base.

**Numerical check.** `test_number_of_strong_liars`: for every odd composite $n < 3000$ the count equals Monier's formula, is positive, and is at most $\varphi(n)/4$ except for $n = 9$; some $n$ reach the bound. `test_miller_rabin_catches_carmichael_numbers`: all 16 Carmichael numbers below $10^5$ are found composite, and at least three quarters of the bases expose each.

## S07 — A few fixed bases are enough

**Statement.** An odd composite $n < 3\,215\,031\,751$ fails the strong test for at least one of the bases 2, 3, 5, 7, and an odd composite $n < 2^{64}$ for at least one of the twelve primes up to 37. For these $n$ the test is a proof of primality.

![Smallest number that passes](figures/strong-bases.svg)

*Figure: $\log_{10}$ of the smallest odd composite number that passes for the first $k$ prime bases, as published (line), and as found here by a search through all odd numbers for $k \le 3$ (dots). The grey line is $2^{64}$.*

**Assumptions and where they break.** The bounds come from exhaustive computer searches, not from a formula. The published least counterexample for the first twelve primes, 318 665 857 834 031 151 167 461, is above $2^{64}$; beyond it the same bases can fail.

**Proof outline.** Search: a composite number that passes for several bases must have prime factors with matching orders, which leaves few candidates. See Jaeschke (1993) and Sorenson and Webster (2017).

**Code.** `miller_rabin` in `src/miller.c`.

**Numerical check.** `test_miller_rabin_agrees_with_the_sieve`: the answer equals that of the sieve of [page 1](01-prime-number-theorem.md) for every $n$ from 0 to $10^7$, with 664 579 primes. `test_miller_rabin_beyond_the_sieve`: $3\,215\,031\,751 = 151 \cdot 751 \cdot 28351$ and $3\,825\,123\,056\,546\,413\,051 = 149491 \cdot 747451 \cdot 34233211$, which pass for the first four and the first nine prime bases, are found composite; $2^{61} - 1$ and $2^{64} - 59$ are found prime and the 58 numbers above the latter composite.

## References

- G. H. Hardy and E. M. Wright, *An Introduction to the Theory of Numbers*, 6th ed., Oxford University Press 2008, chapter 6.
- R. Crandall and C. Pomerance, *Prime Numbers: A Computational Perspective*, 2nd ed., Springer 2005, chapter 3.
- M. O. Rabin, "Probabilistic algorithm for testing primality", *Journal of Number Theory* 12 (1980) 128–138.
- L. Monier, "Evaluation and comparison of two efficient probabilistic primality testing algorithms", *Theoretical Computer Science* 12 (1980) 97–108.
- G. Jaeschke, "On strong pseudoprimes to several bases", *Mathematics of Computation* 61 (1993) 915–926.
- J. Sorenson and J. Webster, "Strong pseudoprimes to twelve prime bases", *Mathematics of Computation* 86 (2017) 985–1003.
- The On-Line Encyclopedia of Integer Sequences, [A002997](https://oeis.org/A002997), [A014233](https://oeis.org/A014233), [A055550](https://oeis.org/A055550), [A055552](https://oeis.org/A055552), [A055553](https://oeis.org/A055553).
