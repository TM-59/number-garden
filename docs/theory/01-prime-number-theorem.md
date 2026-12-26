# 1. The prime number theorem

The primes thin out: below 100 a quarter of the numbers are prime, below $x = 10^8$ only about one in eighteen. The prime number theorem says how fast: the density of primes near $x$ is $1/\ln x$, so the count $\pi(x)$ is close to $\int_2^x \frac{\mathrm{d}t}{\ln t}$, and to $x/\ln x$ to first order. Here $\pi(x)$ is counted exactly by a sieve up to $x = 10^8$ and compared with the logarithmic integral and with the standard tables. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S01 — Counting primes with the sieve of Eratosthenes

**Statement.** Strike out, for every $p$ with $p^2 \le N$ that has not been struck out itself, the multiples $p^2, p^2 + p, p^2 + 2p, \dots \le N$. The numbers $2 \le n \le N$ left over are exactly the primes up to $N$. Counting them gives

| $x$ | 10 | 100 | 1000 | 10⁴ | 10⁵ | 10⁶ | 10⁷ | 10⁸ |
|---|---|---|---|---|---|---|---|---|
| $\pi(x)$ | 4 | 25 | 168 | 1229 | 9592 | 78498 | 664579 | 5761455 |

![The prime-counting function up to 100](figures/staircase.svg)

*Figure: $\pi(x)$ for $x \le 100$ (the staircase), with $\mathrm{li}(x)$ and $x/\ln x$. The staircase climbs by one at every prime; $\mathrm{li}(x)$ runs just above it and $x/\ln x$ below it.*

**Assumptions and where they break.** The sieve needs memory for $N$ marks; here only the odd numbers are kept, one bit each, so $N = 10^8$ takes about 6 MB, and a table of running counts per 64-bit word answers $\pi(x)$ for any $x \le N$ without a second pass. Beyond about $x = 10^{10}$ a segmented sieve or a combinatorial method (Meissel–Lehmer) is needed instead.

**Proof outline.** A composite $n \le N$ has a prime divisor $p \le \sqrt{n} \le \sqrt{N}$, and $n \ge p^2$ is a multiple of $p$, so it is struck out when $p$ is processed; smaller multiples of $p$ have a smaller prime divisor and are struck out earlier. A prime is never a proper multiple of anything, so it is never struck out. See Crandall and Pomerance, *Prime Numbers: A Computational Perspective*, section 3.2.

**Code.** `sieve_init` in `src/primes.c` runs the sieve on the odd numbers up to a limit and builds the running counts; `is_prime`, `next_prime` and `prime_count` read the result; `sieve_free` releases it.

**Numerical check.** `test_prime_counting_table`: `is_prime` and `prime_count` agree with trial division for every $x \le 10^4$, $\pi(x)$ equals the table above at every power of ten, and `next_prime` of the largest prime below $x = 10^8$ is beyond the limit.

## S02 — The logarithmic integral

**Statement.** For $x > 1$ the logarithmic integral $\mathrm{li}(x) = \mathrm{p.v.}\int_0^x \frac{\mathrm{d}t}{\ln t}$ equals (Ramanujan)

$$\mathrm{li}(x) = \gamma + \ln\ln x + \sqrt{x}\sum_{n = 1}^{\infty} \frac{(-1)^{n-1} (\ln x)^n}{n!\, 2^{n-1}} \sum_{k=0}^{\lfloor (n-1)/2 \rfloor} \frac{1}{2k+1},$$

with Euler's constant $\gamma = 0.5772156649\ldots$; the series converges for every $x > 1$. $\mathrm{li}$ is increasing on $(1, \infty)$, tends to $-\infty$ at $x = 1$ and vanishes at Soldner's constant $\mu = 1.4513692348833810\ldots$; $\mathrm{li}(2) = 1.0451637801\ldots$, so $\mathrm{li}(x) = \mathrm{li}(2) + \int_2^x \frac{\mathrm{d}t}{\ln t}$.

![The logarithmic integral near its singularity](figures/li.svg)

*Figure: $\mathrm{li}(x)$ for $1 < x \le 20$ with its zero at $\mu$ (dashed) and the prime staircase $\pi(x)$.*

**Assumptions and where they break.** The series is exact for every $x > 1$, but its terms grow before they fall: their size peaks near $n \approx \ln x$, at about $\sqrt{x}\, (\ln x)^{\ln x} / (\lceil \ln x \rceil!\, 2^{\ln x})$, and they alternate in sign, so some digits cancel. For $x \le 10^8$ ($\ln x \le 18.5$) the cancellation costs about two digits; for much larger $x$ the asymptotic series $\frac{x}{\ln x}\sum_k \frac{k!}{(\ln x)^k}$ or a continued fraction is the better tool.

**Proof outline.** With $t = e^s$, $\mathrm{li}(x) = \mathrm{Ei}(\ln x)$ and $\mathrm{Ei}(y) = \gamma + \ln y + \sum_{n \ge 1} \frac{y^n}{n \cdot n!}$. Ramanujan rewrote this series by multiplying by $e^{-y/2}$ and collecting terms, which gives the form above whose coefficients involve only the partial sums of $1/(2k+1)$; see Berndt, *Ramanujan's Notebooks, Part I*, chapter 3. The value at 2 and the zero $\mu$ (Soldner, 1809) are classical.

**Code.** `logarithmic_integral` in `src/primes.c` sums Ramanujan's series until a term is below $\varepsilon = 10^{-17}$ times the sum and $n$ exceeds $\ln x$.

**Numerical check.** `test_logarithmic_integral`: at $x = 2, 10, 100, \dots, 10^8$, `logarithmic_integral` equals the independent quadrature $\mathrm{li}(2) + \int_{\ln 2}^{\ln x} \frac{e^s}{s}\,\mathrm{d}s$ within a relative $1 \times 10^{-10}$; $\lvert \mathrm{li}(\mu) \rvert \le 10^{-12}$; and $\mathrm{li}(x) - \pi(x)$ at the powers of ten is within 0.5 of the tabulated 2, 5, 10, 17, 38, 130, 339, 754.

## S03 — The prime number theorem

**Statement.** (Hadamard and de la Vallée Poussin, 1896)

$$\lim_{x \to \infty} \frac{\pi(x)}{\mathrm{li}(x)} = 1, \qquad \lim_{x \to \infty} \frac{\pi(x)\ln x}{x} = 1 .$$

The two forms are equivalent because $\mathrm{li}(x) = \frac{x}{\ln x}\big(1 + \frac{1}{\ln x} + O(\frac{1}{\ln^2 x})\big)$, but $\mathrm{li}(x)$ is much the better approximation: with the error term of de la Vallée Poussin, $\pi(x) = \mathrm{li}(x) + O\big(x e^{-c\sqrt{\ln x}}\big)$, while $\pi(x) - x/\ln x$ is of the order of $x/\ln^2 x$. On the powers of ten the distance $\lvert 1 - \pi(x)/\mathrm{li}(x) \rvert$ falls at every step, to $1.3 \times 10^{-4}$ at $x = 10^8$, whereas $\pi(x)\ln x/x$ falls only from $x = 10^3$ on and is still about $1.06$ at $x = 10^8$ (its excess over 1 is roughly $1/\ln x$).

![The two ratios of the prime number theorem](figures/ratio.svg)

*Figure: $\pi(x)/\mathrm{li}(x)$ and $\pi(x)\ln x / x$ against $\log_{10} x$ for $x = 10$ to $x = 10^8$, and the limit 1. The first is within a fraction of a percent of 1 from $x \approx 10^5$ on; the second approaches 1 from above, slowly.*

**Assumptions and where they break.** The theorem is a limit: it fixes no error at any given $x$. The decrease seen here on the powers of ten is not a theorem either; between them the ratio wobbles with the gaps between primes, and Littlewood (1914) proved that $\pi(x) - \mathrm{li}(x)$ changes sign infinitely often, far beyond the range checked here. The size of the error is tied to the zeros of the Riemann zeta function (S04).

**Proof outline.** The theorem is equivalent to $\psi(x) = \sum_{p^k \le x} \ln p \sim x$. Writing $-\zeta'(s)/\zeta(s) = \sum_n \Lambda(n) n^{-s}$ and inverting by Perron's formula, the main term $x$ comes from the pole of $\zeta$ at $s = 1$; the key fact is that $\zeta(s) \ne 0$ on the line $\mathrm{Re}\, s = 1$, which follows from $3 + 4\cos\theta + \cos 2\theta \ge 0$. Newman's short proof via a Tauberian theorem is in Zagier, *Newman's short proof of the prime number theorem*, American Mathematical Monthly 104 (1997). Partial summation turns $\psi(x) \sim x$ into $\pi(x) \sim \mathrm{li}(x)$.

**Code.** `prime_count` gives $\pi(x)$ from the sieve of S01 and `logarithmic_integral` gives $\mathrm{li}(x)$ as in S02; the ratios are formed in the test and in the figure generator.

**Numerical check.** `test_ratio_approaches_one`: $\lvert 1 - \pi(x)/\mathrm{li}(x) \rvert$ is strictly smaller at each power of ten from $x = 10$ to $x = 10^8$ than at the one before, and at most $2 \times 10^{-4}$ at $x = 10^8$; $\pi(x)\ln x/x$ is strictly smaller at each power of ten from $x = 10^3$ to $x = 10^8$ than at the one before, and above 1.

## S04 — Explicit bounds

**Statement.** For real $x$,

$$\frac{x}{\ln x} < \pi(x) \quad (x \ge 17), \qquad \pi(x) < 1.25506\,\frac{x}{\ln x} \quad (x > 1)$$

(Rosser and Schoenfeld, 1962), and in the range checked here

$$\pi(x) < \mathrm{li}(x) \quad (2 \le x \le 10^8), \qquad \mathrm{li}(x) - \pi(x) < \frac{\sqrt{x}\,\ln x}{8\pi} \quad (2657 \le x \le 10^8),$$

the second being Schoenfeld's bound (1976), which he proved for all $x \ge 2657$ assuming the Riemann hypothesis.

![The gap between li(x) and pi(x) against Schoenfeld's bound](figures/bounds.svg)

*Figure: $\log_{10}\big(\mathrm{li}(x) - \pi(x)\big)$ and $\log_{10}$ of Schoenfeld's bound $\sqrt{x}\ln x/(8\pi)$ against $\log_{10} x$. The gap grows roughly like $\sqrt{x}/\ln x$, the bound like $\sqrt{x}\ln x$: just above 2657 the two are close (the largest ratio of gap to bound over the primes is 0.98, just below the prime 2659), and by $x = 10^8$ the gap is about a tenth of the bound.*

**Assumptions and where they break.** The Rosser–Schoenfeld bounds are unconditional; the constant 1.25506 is attained (rounded up) at $x = 113$, where $\pi(x) = 30$ and $\pi(x)\ln x / x = 1.2550587$. Schoenfeld's bound for all $x$ is equivalent to the Riemann hypothesis, so it is checked here only as a fact about $x \le 10^8$. $\pi(x) < \mathrm{li}(x)$ fails for some $x$ (Littlewood), but the first such $x$ is far beyond $x = 10^8$.

**Proof outline.** Rosser and Schoenfeld, *Approximate formulas for some functions of prime numbers*, Illinois J. Math. 6 (1962), theorem 1 and its corollaries: explicit zero-free regions and a finite computation. Schoenfeld, *Sharper bounds for the Chebyshev functions θ(x) and ψ(x). II*, Math. Comp. 30 (1976), corollary 1. Between consecutive primes $p_n \le x < p_{n+1}$, $\pi(x) = n$ is constant while $x/\ln x$ (for $x > e$), $\mathrm{li}(x)$ and $\mathrm{li}(x) - \sqrt{x}\ln x/(8\pi)$ increase with $x$; so each bound is tightest at one end of the interval, and checking it there checks it for every real $x$ in the interval: $n - 1 > p_n/\ln p_n$ (just below $p_n$) for the first, $n < 1.25506\, p_n/\ln p_n$ (at $p_n$) for the second, $\mathrm{li}(p_n) > n$ for the third and $\mathrm{li}(p_n) - (n - 1) < \sqrt{p_n}\ln p_n/(8\pi)$ (just below $p_n$) for the fourth.

**Code.** `next_prime` walks through the primes of the sieve, `prime_count` gives $n$ and `logarithmic_integral` gives $\mathrm{li}(p_n)$.

**Numerical check.** `test_explicit_bounds`: at every prime $p_n \le 10^8$, the four inequalities above hold at the ends of the interval where they are tightest (for the first and the fourth only on intervals inside their range: from $p_n = 19$, whose interval starts at the prime 17, and from the prime after 2657, which is itself prime), and the interval from the largest prime to $x = 10^8$ is checked at $x = 10^8$.
