# Theory handbook

Why the program is correct, from the repository alone: every theorem the code relies on, each stated in Markdown **with a figure**, its assumptions, a proof outline or a reference, the place in the code that implements it, and the test that checks it numerically within a stated tolerance.

- Conventions: $\pi(x)$ is the number of primes $p \le x$ (here $\pi$ is never the circle constant unless written as a number); $\ln$ is the natural logarithm; $\mathrm{li}(x) = \mathrm{p.v.}\int_0^x \frac{\mathrm{d}t}{\ln t}$ is the logarithmic integral; $f \sim g$ means $f/g \to 1$.
- The tabulated values used by the checks are the prime counts $\pi(x)$ at the powers of ten from $x = 10$ to $x = 10^8$ and $\mathrm{li}(x) - \pi(x)$ rounded to the nearest integer at the same points, as found in the standard tables (for example the table of $\pi(x)$ in the article *Prime-counting function* of the English Wikipedia, or OEIS A006880).
- Figures and the numbers quoted in the text are produced by the code itself: `make theory-figs` rewrites [figures/](figures/) and [figures/values.md](figures/values.md).
- `make theory-check` fails when a statement has no figure, a link or figure is broken, a referenced function or test no longer exists, or a public function is missing from the tables below.

## Pages

1. [The prime number theorem](01-prime-number-theorem.md) — counting primes with a sieve, the logarithmic integral, the ratio $\pi(x)/\mathrm{li}(x) \to 1$ and explicit bounds

## How the pieces depend on each other

```mermaid
flowchart TD
    S01["S01 pi(x) by the sieve of Eratosthenes"] --> S03["S03 pi(x)/li(x) -> 1 and pi(x) ln x / x -> 1"]
    S02["S02 li(x) by Ramanujan's series"] --> S03
    S01 --> S04["S04 explicit bounds at every prime up to 10^8"]
    S02 --> S04
```

## Coverage: statement → page → figure → code → test

| ID | Statement | Page | Figure | Code | Test |
|---|---|---|---|---|---|
| S01 | The sieve of Eratosthenes leaves exactly the primes; it gives $\pi(x)$ equal to the tabulated counts at $x = 10, 100, \dots, 10^8$ | [1](01-prime-number-theorem.md) | `figures/staircase.svg` | `src/primes.c#sieve_init`, `src/primes.c#sieve_free`, `src/primes.c#is_prime`, `src/primes.c#next_prime`, `src/primes.c#prime_count` | `tests/test_primes.c#test_prime_counting_table` |
| S02 | $\mathrm{li}(x) = \gamma + \ln\ln x + \sqrt{x}\sum_{n \ge 1} \frac{(-1)^{n-1} (\ln x)^n}{n!\, 2^{n-1}} \sum_{k=0}^{\lfloor (n-1)/2 \rfloor} \frac{1}{2k+1}$ for $x > 1$ (Ramanujan); $\mathrm{li}$ vanishes at Soldner's constant $\mu = 1.4513692\ldots$ | [1](01-prime-number-theorem.md) | `figures/li.svg` | `src/primes.c#logarithmic_integral` | `tests/test_primes.c#test_logarithmic_integral` |
| S03 | Prime number theorem: $\pi(x) \sim \mathrm{li}(x) \sim x/\ln x$; on the powers of ten $\lvert 1 - \pi(x)/\mathrm{li}(x) \rvert$ falls at every step, to $1.3 \times 10^{-4}$ at $x = 10^8$, while $\pi(x)\ln x / x$ is still about 6 % above 1 | [1](01-prime-number-theorem.md) | `figures/ratio.svg` | `src/primes.c#prime_count`, `src/primes.c#logarithmic_integral` | `tests/test_primes.c#test_ratio_approaches_one` |
| S04 | Explicit bounds: $x/\ln x < \pi(x)$ for $x \ge 17$ and $\pi(x) < 1.25506\, x/\ln x$ for $x > 1$ (Rosser and Schoenfeld); $\pi(x) < \mathrm{li}(x)$ and, for $x \ge 2657$, $\mathrm{li}(x) - \pi(x) < \sqrt{x}\ln x / (8\pi)$ (Schoenfeld, under the Riemann hypothesis), all checked for every real $x \le 10^8$ | [1](01-prime-number-theorem.md) | `figures/bounds.svg` | `src/primes.c#next_prime`, `src/primes.c#prime_count`, `src/primes.c#logarithmic_integral` | `tests/test_primes.c#test_explicit_bounds` |

## Checks and tolerances

The sieve runs once up to $x = 10^8$. The tabulated values are written out in `tests/test_primes.c`; the logarithmic integral is computed there again, independently of `src/primes.c`, as $\mathrm{li}(2) + \int_{\ln 2}^{\ln x} \frac{e^s}{s}\,\mathrm{d}s$ by the composite three-point Gauss–Legendre rule on 20 000 cells, with $\mathrm{li}(2) = 1.0451637801174927848$.

| Test | What is compared | Tolerance |
|---|---|---|
| `test_prime_counting_table` | `is_prime` and `prime_count` against trial division for every $x \le 10^4$; $\pi(x)$ at $x = 10, 100, \dots, 10^8$ against 4, 25, 168, 1229, 9592, 78498, 664579, 5761455; `next_prime` of the largest prime below $x = 10^8$ | exact |
| `test_logarithmic_integral` | $\mathrm{li}(x)$ against the quadrature at $x = 2, 10, 100, \dots, 10^8$; $\mathrm{li}(\mu)$ against 0; $\mathrm{li}(x) - \pi(x)$ at the powers of ten against the tabulated 2, 5, 10, 17, 38, 130, 339, 754 | $1 \times 10^{-10}$ (relative); $1 \times 10^{-12}$ (absolute); within 0.5 |
| `test_ratio_approaches_one` | $\lvert 1 - \pi(x)/\mathrm{li}(x) \rvert$ at $x = 10, \dots, 10^8$ falls at every step; that distance at $x = 10^8$; $\pi(x)\ln x / x$ falls at every step from $x = 10^3$ and is above 1 | strictly; $\le 2 \times 10^{-4}$; strictly |
| `test_explicit_bounds` | at every prime $p \le 10^8$, the bounds of S04 at the ends of the interval between consecutive primes where they are tightest | strict inequalities |

## Public functions that state no law

These are plumbing; they appear here so that the check can tell "not a law" from "forgotten".

| Function | What it is |
|---|---|
| `src/svg.c#svg_plot` | writes the line and point charts of this handbook (`make theory-figs`) |
