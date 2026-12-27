# number-garden

Algebra and number theory in C11: primes, finite fields, groups and elliptic curves, each theorem checked numerically.

Plain C11 with only `libm`. Every theorem the code relies on is stated in the theory handbook ([docs/theory](docs/theory/README.md)) with its assumptions, a proof outline or a reference, a figure, the function that implements it and the test that checks it numerically.

## Models

### The prime number theorem

The number $\pi(x)$ of primes up to $x$ is counted exactly by a sieve of Eratosthenes on the odd numbers up to $x = 10^8$ (one bit per number, about 6 MB) and compared with the logarithmic integral $\mathrm{li}(x)$, evaluated by Ramanujan's series. The prime number theorem says $\pi(x)/\mathrm{li}(x) \to 1$; the checks also cover the standard tables and the explicit bounds of Rosser and Schoenfeld at every prime up to $x = 10^8$ ([src/primes.c](src/primes.c), theory in [docs/theory/01-prime-number-theorem.md](docs/theory/01-prime-number-theorem.md)).

![The two ratios of the prime number theorem](docs/theory/figures/ratio.svg)

![The prime-counting function up to 100](docs/theory/figures/staircase.svg)

What `make test` compares with theory (measured on the current code):

| $x$ | $\pi(x)$ (sieve = table) | $\mathrm{li}(x)$ | $\mathrm{li}(x) - \pi(x)$ (table) | $\pi(x)/\mathrm{li}(x)$ | $\pi(x)\ln x / x$ |
|---|---|---|---|---|---|
| 10 | 4 | 6.1656 | 2.1656 (2) | 0.648760919 | 0.921034037 |
| 100 | 25 | 30.1261 | 5.1261 (5) | 0.829844072 | 1.151292546 |
| 1000 | 168 | 177.6097 | 9.6097 (10) | 0.945894508 | 1.160502887 |
| 10⁴ | 1229 | 1246.1372 | 17.1372 (17) | 0.986247730 | 1.131950832 |
| 10⁵ | 9592 | 9629.8090 | 37.8090 (38) | 0.996073754 | 1.104319811 |
| 10⁶ | 78498 | 78627.5492 | 129.5492 (130) | 0.998352369 | 1.084489948 |
| 10⁷ | 664579 | 664918.4050 | 339.4050 (339) | 0.999489554 | 1.071174789 |
| 10⁸ | 5761455 | 5762209.3754 | 754.3754 (754) | 0.999869082 | 1.061299232 |

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| $\pi(x)$ at the powers of ten, and for every $x \le 10^4$ by trial division | equal | the table | exact |
| $\mathrm{li}(x)$ against an independent quadrature, $x = 2, 10, \dots, 10^8$ | largest relative error $3.8 \times 10^{-15}$ | the same integral | $1 \times 10^{-10}$ |
| $\lvert 1 - \pi(x)/\mathrm{li}(x) \rvert$ at $x = 10^8$ | $1.31 \times 10^{-4}$, smaller at every power of ten | tends to 0 | $\le 2 \times 10^{-4}$ |
| $x/\ln x < \pi(x) < 1.25506\, x/\ln x$, $\pi(x) < \mathrm{li}(x)$ and Schoenfeld's $\mathrm{li}(x) - \pi(x) < \sqrt{x}\ln x / (8\pi)$ | hold at all 5761455 primes; tightest $\pi(x)\ln x/x = 1.2550587$ at 113 and gap/bound = 0.98 just below 2659 | Rosser and Schoenfeld | strict |

$\mathrm{li}(x)$ is the far better approximation: at $x = 10^8$ it is off by 754, while $x/\ln x$ is off by about 6 %.

### Fermat's little theorem and the Miller–Rabin test

Raising a few small numbers to a power modulo $n$ decides whether $n$ is prime: exactly, for every 64-bit number ([src/miller.c](src/miller.c), theory in [docs/theory/02-miller-rabin.md](docs/theory/02-miller-rabin.md)). Fermat's theorem alone is fooled by Carmichael numbers such as 561; the strong test exposes each of them with at least three quarters of the bases.

![Composite numbers that look prime](docs/theory/figures/pseudoprimes.svg)

| Check (all exact) | Measured | Expected |
|---|---|---|
| Test against the sieve, every $n \le 10^7$ | 664 579 primes, 0 differences | $\pi(10^7) = 664\,579$ |
| $a^{p-1} \equiv 1 \pmod p$, all $a < p < 3000$ | 593 393 of 593 393 pairs | all |
| Base-2 pseudoprimes, strong ones and Carmichael numbers below $10^7$ | 750, 162, 105 | the same (OEIS) |
| Liars of every odd composite $n < 3000$ | equal to Monier's formula | at most $\varphi(n)/4$ for $n \ne 9$ |
| 3 825 123 056 546 413 051, which passes for the first nine prime bases | composite | $149491 \cdot 747451 \cdot 34233211$ |

### The Chinese remainder theorem

Remainders by coprime moduli fix a number below their product; for other moduli there is a solution exactly when the remainders agree modulo every common divisor ([src/crt.c](src/crt.c), theory in [docs/theory/03-chinese-remainder.md](docs/theory/03-chinese-remainder.md)).

![Remainders of x by 7 and 9](docs/theory/figures/crt-grid.svg)

| Check (all exact) | Measured | Expected |
|---|---|---|
| Random systems, 2 to 8 coprime moduli, periods up to $1.8 \times 10^{19}$ | 100 000 of 100 000 recovered | the number the remainders were made from |
| All residues modulo 7, 8, 9, 11 | 5544 different numbers | $7 \cdot 8 \cdot 9 \cdot 11 = 5544$ |
| All 90 000 systems with two moduli up to 24 | 64 664 solvable, each equal to a search | sum of the least common multiples |

### Quadratic reciprocity

Whether $p$ is a square modulo $q$ and whether $q$ is a square modulo $p$ have the same answer, unless both primes leave the remainder 3 by 4 ([src/reciprocity.c](src/reciprocity.c), theory in [docs/theory/04-reciprocity.md](docs/theory/04-reciprocity.md)). The law is tested on symbols from Euler's criterion, which does not use it, and then used to compute the Jacobi symbol without factoring.

![Pairs of primes where p is a square modulo q](docs/theory/figures/reciprocity.svg)

| Check (all exact) | Measured |
|---|---|
| The law for the pairs of odd primes below $10^4$ | holds for 753 378 of 753 378 |
| Euler's criterion against a list of squares, $p < 1000$ | 76 125 symbols, 0 wrong |
| Jacobi symbol against the product of Legendre symbols, odd $n < 1000$ | 500 000 symbols, 0 wrong |
| Jacobi symbol against Euler's criterion modulo $2^{64} - 59$ | 20 000 of 20 000 equal |

### Finite fields

There is a field with $q$ elements for every prime power $q = p^n$: polynomials modulo an irreducible one. Its non-zero elements are the powers of a single one ([src/field.c](src/field.c), theory in [docs/theory/05-finite-fields.md](docs/theory/05-finite-fields.md)).

![Powers in the field with 256 elements](docs/theory/figures/field-powers.svg)

| Check (all exact) | Measured |
|---|---|
| The powers of the primitive element are all non-zero elements, every field below 5000 elements | 711 of 711 fields, 1 598 902 elements |
| Irreducible polynomials against Gauss's formula, $p \le 11$, $p^n < 5000$ | 31 of 31 counts equal |
| Field axioms in 15 fields with up to 32 elements | 89 280 triples, 0 violations |
| $\varphi(d)$ elements of every order $d$, six fields | equal |
| Field with 256 elements | polynomial and products of the AES standard |

### Burnside's lemma

The number of different objects up to symmetry is the mean number of objects that a symmetry leaves unchanged ([src/burnside.c](src/burnside.c), theory in [docs/theory/06-burnside.md](docs/theory/06-burnside.md)). It counts necklaces, bracelets and coloured cubes without writing them down; the tests do write them down.

![Necklaces and bracelets of n beads](docs/theory/figures/necklaces.svg)

| Check (all exact) | Formula | Counted one by one |
|---|---|---|
| Necklaces and bracelets of 16 beads in two colours | 4116, 2250 | 4116, 2250 |
| All pairs with $k \le 5$ colours, $n \le 16$ beads, $k^n \le 100\,000$ | 57 pairs | 57 of 57 equal |
| Faces, edges, corners of the cube in three colours | 57, 22 815, 333 | 57, 22 815, 333 |

## Running

```sh
make               # build the tests and the figure generator
make test          # the models against theory (a few seconds: the sieve runs to 10^8)
make check         # build, tests and the theory handbook check
make theory-figs   # regenerate docs/theory/figures and values.md
make theory-check  # docs/theory against the code
```

Needs a C11 compiler and `make`; the handbook check needs Python 3 (standard library only).

## Planned models

Algebra and number theory: Elliptic curves over finite fields and Hasse's bound, RSA correctness, Continued fractions and Pell's equation.

## License

MIT, see [LICENSE](LICENSE).
