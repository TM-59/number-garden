# 3. The Chinese remainder theorem

A number is known as soon as its remainders are known, if the divisors have nothing in common. Computers use this to replace one calculation with large numbers by several with small ones. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S08 — Coprime moduli

**Statement.** Let $m_1, \dots, m_k$ be pairwise coprime and $M = m_1 \cdots m_k$. For all $r_1, \dots, r_k$ the system

$$x \equiv r_i \pmod{m_i}, \qquad i = 1, \dots, k,$$

has exactly one solution $0 \le x < M$. In other words $\mathbb{Z}/M \cong \mathbb{Z}/m_1 \times \dots \times \mathbb{Z}/m_k$.

![Remainders of 0 to 62 by 7 and 9](figures/crt-grid.svg)

*Figure: the points $(x \bmod 7, x \bmod 9)$ for $x = 0, \dots, 62$ fill the 63 places of the grid once each. The coloured lines follow $x$ from 0 to 17: one step to the right and up each time, back to 0 at the edges.*

**Assumptions and where they break.** The moduli must be coprime in pairs; S09 says what happens otherwise.

**Proof outline.** Two solutions differ by a multiple of every $m_i$, hence of $M$, so $x \mapsto (x \bmod m_i)_i$ is one to one; both sides have $M$ elements. For the solution itself, add one congruence at a time: from $x \equiv x_0 \pmod{P}$ go to $x_0 + Pt$ with $t \equiv (r - x_0)P^{-1} \pmod{m}$. See Hardy and Wright, theorem 121, and Knuth, section 4.3.2.

**Code.** `mod_inverse` in `src/crt.c` is Euclid's extended algorithm; `crt_solve` adds the congruences one at a time (Garner's method), so no intermediate number exceeds the final period.

**Numerical check.** All checks are exact. `test_inverse`: for every modulus from 2 to 400 the inverse exists exactly when $\gcd(a, m) = 1$ and gives $ab \equiv 1$. `test_residues_and_numbers_correspond_one_to_one`: all 5544 residues modulo 7, 8, 9 and 11 lead to different numbers. `test_sun_zi`: the oldest known problem of this kind, remainders 2, 3, 2 for 3, 5, 7, has the solution 23. `test_random_systems`: 100 000 random systems with periods up to $2^{64}$ return the number from which the remainders were made.

## S09 — Moduli with a common factor

**Statement.** For any moduli the system has a solution if and only if

$$r_i \equiv r_j \pmod{\gcd(m_i, m_j)} \quad\text{for all } i, j,$$

and then exactly one below $\operatorname{lcm}(m_1, \dots, m_k)$. Of the $m_1m_2$ systems with two congruences the share $1/\gcd(m_1, m_2)$ can be solved.

![Share of solvable systems](figures/crt-share.svg)

*Figure: share of the $12m$ systems $x \equiv r_1 \pmod{12}$, $x \equiv r_2 \pmod{m}$ that have a solution, counted (dots), and $1/\gcd(12, m)$ (line).*

**Assumptions and where they break.** None on the moduli. In the program the period must fit into 64 bits; otherwise `crt_solve` says so instead of returning a wrong number.

**Proof outline.** With $g = \gcd(P, m)$ the equation $x_0 + Pt \equiv r \pmod m$ needs $g \mid r - x_0$; then divide by $g$, after which $P/g$ is invertible modulo $m/g$. There are $\operatorname{lcm}(m_1, m_2)$ numbers and so as many solvable systems, of $m_1m_2$. See Knuth, section 4.3.2, exercise 3.

**Code.** `crt_solve` in `src/crt.c`.

**Numerical check.** `test_moduli_with_a_common_factor`: for all 90 000 systems with two moduli up to 24 the answer equals that of trying every $x$, and the solvable ones add up to the sum of the least common multiples. `test_impossible_systems_are_reported`: a contradictory system and one whose period exceeds 64 bits are refused.

## References

- G. H. Hardy and E. M. Wright, *An Introduction to the Theory of Numbers*, 6th ed., Oxford University Press 2008, chapter 8.
- D. E. Knuth, *The Art of Computer Programming*, vol. 2, 3rd ed., Addison-Wesley 1997, section 4.3.2.
