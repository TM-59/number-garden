# 6. Burnside's lemma

How many different necklaces can be made from six beads in two colours? There are 64 strings, but a necklace can be turned, so many strings are the same necklace. Dividing 64 by 6 does not even give a whole number, because some necklaces look the same after fewer than six turns. Burnside's lemma counts correctly by looking at the symmetries instead of the necklaces. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S16 — The number of orbits is the mean number of fixed points

**Statement.** Let a finite group $G$ act on a finite set $X$, and let $X^g$ be the elements that $g$ leaves as they are. The number of orbits is

$$\lvert X/G \rvert = \frac{1}{\lvert G \rvert}\sum_{g \in G}\lvert X^g \rvert .$$

If $G$ permutes $n$ places and $X$ is the set of colourings of the places with $k$ colours, $\lvert X^g \rvert = k^{c(g)}$ with $c(g)$ the number of cycles of $g$.

![Colourings left unchanged by each turn](figures/burnside-fixed.svg)

*Figure: $\log_2$ of the number of strings of 12 beads in two colours that a turn by $j$ places leaves unchanged, $2^{\gcd(j, 12)}$ (dots). Their mean, 352, is the number of necklaces (line).*

**Assumptions and where they break.** $G$ must be closed: with some of the symmetries left out, the mean need not be a whole number. The colours themselves are not exchanged.

**Proof outline.** Count the pairs $(g, x)$ with $gx = x$ in two ways. For each $x$ there are $\lvert G \rvert / \lvert Gx \rvert$ of them (orbit and stabiliser), so every orbit contributes $\lvert G \rvert$. A colouring is unchanged by $g$ when it is constant on every cycle. See Cameron, *Permutation Groups*, section 1.7. The lemma is older than Burnside's book of 1897; Cauchy and Frobenius had it.

**Code.** `group_generate` in `src/burnside.c` multiplies by the generators until nothing new appears; `fixed_colourings` counts cycles; `count_orbits` takes the mean.

**Numerical check.** All checks are exact. `test_generated_groups`: a turn, a turn and a reflection, and a turn and an exchange of five places generate groups of order 5, 10 and 120. `test_fixed_colourings_and_stabilisers`: for the rotations of the cube acting on its faces, edges and corners in two colours, $k^{c(g)}$ equals a count, and orbit times stabiliser is 24 for every colouring.

## S17 — Necklaces and bracelets

**Statement.** The number of necklaces of $n$ beads in $k$ colours is

$$N(n, k) = \frac1n\sum_{d \mid n}\varphi(d)\,k^{n/d},$$

and if they may also be turned over (bracelets)

$$B(n, k) = \frac12 N(n, k) + \begin{cases}\frac12 k^{(n+1)/2} & n \text{ odd},\\ \frac14(k+1)k^{n/2} & n \text{ even}.\end{cases}$$

![Number of necklaces and bracelets](figures/necklaces.svg)

*Figure: $\log_{10}$ of the number of necklaces and bracelets in two and three colours against $n$, from the formulas (lines) and by writing down all strings (dots).*

**Assumptions and where they break.** All beads of one colour are alike.

**Proof outline.** A turn by $j$ places has $\gcd(j, n)$ cycles, and $\varphi(d)$ of the turns have $\gcd(j, n) = n/d$; put this into S16. A reflection of an odd ring fixes one bead; of the reflections of an even ring one half fixes two beads and the other half none. For a prime number $p$ of beads the formula says that $p$ divides $k^p - k$: Fermat's theorem, [S05](02-miller-rabin.md), once more. See Graham, Knuth and Patashnik, section 4.9.

**Code.** `necklaces` and `bracelets` in `src/burnside.c`.

**Numerical check.** `test_necklaces_against_enumeration`: both numbers, by formula and by the mean of S16, equal a count of all strings that are the smallest among their images, for one to five colours and up to 100 000 strings. `test_necklaces_with_a_prime_number_of_beads`: $(k^p - k)/p + k$ necklaces for the primes up to 13 and up to nine colours.

## S18 — Colourings of the cube

**Statement.** Up to its 24 rotations the cube has

$$\frac{k^6 + 3k^4 + 12k^3 + 8k^2}{24}, \qquad \frac{k^{12} + 6k^7 + 3k^6 + 8k^4 + 6k^3}{24}, \qquad \frac{k^8 + 17k^4 + 6k^2}{24}$$

colourings of its faces, edges and corners with at most $k$ colours.

![Colourings of the cube](figures/cube.svg)

*Figure: $\log_{10}$ of the number of colourings against $k$, from the formulas (lines) and by writing down all colourings (dots).*

**Assumptions and where they break.** The cube can be turned, but not reflected.

**Proof outline.** Besides the identity there are 6 quarter turns and 3 half turns about face axes, 6 half turns about edge axes and 8 turns by a third about diagonals. On the faces they have 3, 4, 3 and 2 cycles; on the edges 3, 6, 7 and 4; on the corners 2, 4, 4 and 4. Put this into S16. See Cameron, *Permutation Groups*, chapter 1.

**Code.** `cube_group` moves the points with coordinates $-1$, 0, 1 by two quarter turns, which generate the group.

**Numerical check.** `test_colourings_of_the_cube`: for $k \le 9$ the mean over the generated group equals the polynomials, and for up to 600 000 colourings also a count of all of them.

## References

- P. J. Cameron, *Permutation Groups*, Cambridge University Press 1999, chapter 1.
- R. L. Graham, D. E. Knuth and O. Patashnik, *Concrete Mathematics*, 2nd ed., Addison-Wesley 1994, section 4.9.
- W. Burnside, *Theory of Groups of Finite Order*, Cambridge University Press 1897.
