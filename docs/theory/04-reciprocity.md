# 4. Quadratic reciprocity

Is 5 a square modulo 9973? Is 9973 a square modulo 5? The two questions look unrelated, yet the answers are tied together. This law, Gauss's favourite theorem, also gives a way to answer such questions as fast as a greatest common divisor. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S10 — Euler's criterion

**Statement.** Let $p$ be an odd prime. Of the $p - 1$ non-zero residues exactly half are squares, and the Legendre symbol, $1$ for non-zero squares, $-1$ for non-squares and $0$ for multiples of $p$, is

$$\left(\frac{a}{p}\right) \equiv a^{(p-1)/2} \pmod p .$$

![Squares modulo the primes](figures/squares.svg)

*Figure: the non-zero squares modulo each prime $p < 100$. For $p \equiv 1 \pmod 4$ the pattern is symmetric about $p/2$, because $-1$ is a square; for $p \equiv 3 \pmod 4$ exactly one of $a$ and $p - a$ is a square.*

**Assumptions and where they break.** $p$ is an odd prime. For composite moduli the power can be any residue.

**Proof outline.** $x$ and $-x$ have the same square, and no other number has, so there are $(p-1)/2$ squares. Each satisfies $a^{(p-1)/2} = x^{p-1} = 1$; the polynomial $X^{(p-1)/2} - 1$ has no more roots than that, and for all others the power is the other square root of 1. See Hardy and Wright, theorem 83.

**Code.** `legendre` in `src/reciprocity.c`.

**Numerical check.** All checks are exact. `test_euler_criterion`: for every $0 \le a < p$ and every odd prime $p < 1000$ the symbol agrees with a list of the squares, made by squaring.

## S11 — The law of quadratic reciprocity

**Statement.** For different odd primes $p$ and $q$

$$\left(\frac{p}{q}\right)\left(\frac{q}{p}\right) = (-1)^{\frac{p-1}{2}\cdot\frac{q-1}{2}},$$

that is, the two symbols are equal unless both primes leave the remainder 3 by 4. In addition

$$\left(\frac{-1}{p}\right) = (-1)^{(p-1)/2}, \qquad \left(\frac{2}{p}\right) = (-1)^{(p^2-1)/8} .$$

![Symbols of pairs of primes](figures/reciprocity.svg)

*Figure: a dot at $(p, q)$ where $p$ is a square modulo $q$, for the odd primes below 120. Blue dots have a mirror image across the diagonal; red dots, all with $p \equiv q \equiv 3 \pmod 4$, have none.*

**Assumptions and where they break.** $p \ne q$, both odd primes; for composite odd numbers without a common factor the same law holds for the Jacobi symbol of S12.

**Proof outline.** Gauss's lemma turns $(q/p)$ into the parity of the number of lattice points $(x, y)$, $0 < x < p/2$, $0 < y < q/2$, below the line $y = qx/p$, and $(p/q)$ into those above. Together they are $\frac{p-1}{2}\cdot\frac{q-1}{2}$ points (Eisenstein). See Hardy and Wright, theorems 95, 82 and 98.

**Code.** `legendre` computes both symbols by Euler's criterion, which does not use the law.

**Numerical check.** `test_law_of_quadratic_reciprocity`: the law for all 753 378 pairs of odd primes below $10^4$. `test_supplementary_laws`: the symbols of $-1$ and 2 for the 1228 primes.

## S12 — The Jacobi symbol

**Statement.** For odd $n = p_1 \cdots p_k$ (with repetition) define $(a/n) = (a/p_1)\cdots(a/p_k)$. It obeys the laws of S11 with $p, q$ replaced by any odd coprime numbers, so it can be computed by divisions with remainder, without knowing the $p_i$. But $(a/n) = 1$ no longer means that $a$ is a square: among the $\varphi(n)$ residues prime to $n$, with $r$ different prime factors,

$$\frac{\varphi(n)}{2^r} \text{ are squares, while } \left(\frac{a}{n}\right) = 1 \text{ for } \frac{\varphi(n)}{2} \text{ of them } (n \text{ not a square}).$$

![Share of squares among the residues with symbol 1](figures/jacobi-share.svg)

*Figure: share of true squares among the residues with $(a/n) = 1$, for the odd $n < 500$ that are not squares: 1, 1/2 and 1/4 for one, two and three different prime factors.*

**Assumptions and where they break.** $n$ odd. For a square $n$ the symbol is 1 for all residues prime to $n$.

**Proof outline.** Both sides of the laws are multiplicative in $n$, because $\frac{mn-1}{2} \equiv \frac{m-1}{2} + \frac{n-1}{2} \pmod 2$ and similarly for $(n^2-1)/8$. By the [Chinese remainder theorem](03-chinese-remainder.md) $a$ is a square modulo $n$ only if it is one modulo every prime factor, which halves the number $r$ times; the symbol asks only for an even number of $-1$. See Crandall and Pomerance, section 2.3.

**Code.** `jacobi` in `src/reciprocity.c` takes out factors 2 and turns the symbol over, as in Euclid's algorithm.

**Numerical check.** `test_jacobi_symbol`: against the product of Legendre symbols for all odd $n < 1000$ and $0 \le a < 2n$. `test_symbol_one_does_not_mean_square`: both counts for all odd $n < 1000$. `test_large_numbers`: against Euler's criterion for 20 000 numbers modulo the prime $2^{64} - 59$.

## References

- G. H. Hardy and E. M. Wright, *An Introduction to the Theory of Numbers*, 6th ed., Oxford University Press 2008, chapter 6.
- R. Crandall and C. Pomerance, *Prime Numbers: A Computational Perspective*, 2nd ed., Springer 2005, section 2.3.
