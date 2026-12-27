# 5. Finite fields

Calculating modulo a prime $p$ gives a field with $p$ elements. Modulo 4 it does not work, since $2 \cdot 2 = 0$, but there is a field with 4 elements all the same, and one for every power of a prime. Codes on discs and the encryption of web pages calculate in the one with 256. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S13 — A field for every prime power

**Statement.** Let $p$ be prime and $f$ a monic irreducible polynomial of degree $n$ over $\mathbb{F}_p$. The polynomials of degree below $n$, added and multiplied modulo $f$, form a field with $q = p^n$ elements. Such an $f$ exists for every $n$: their number is (Gauss)

$$N_p(n) = \frac1n\sum_{d \mid n}\mu(d)\,p^{n/d} > 0 .$$

![Number of irreducible polynomials](figures/irreducible.svg)

*Figure: $\log_{10} N_p(n)$ against $n$ for $p = 2, 3, 5$, counted by trial division (dots) and from Gauss's formula (lines). About one polynomial in $n$ is irreducible.*

**Assumptions and where they break.** If $f$ has a factor, that factor has no inverse modulo $f$. A field with a number of elements that is not a prime power does not exist, and two fields with the same number are the same up to names.

**Proof outline.** For $g \ne 0$ of degree below $n$, $\gcd(f, g) = 1$, and Euclid's algorithm gives $uf + vg = 1$, so $v$ is the inverse of $g$. For the count, $X^{p^n} - X$ is the product of all monic irreducible polynomials whose degree divides $n$; compare degrees and invert with Möbius's formula. See Lidl and Niederreiter, theorems 1.61, 2.5 and 3.25.

**Code.** `poly_irreducible` in `src/field.c` tries all divisors up to degree $n/2$; `gf_init` takes the first irreducible polynomial; `gf_add` and `gf_mul` calculate modulo it. An element is written as the number whose digits in base $p$ are its coefficients.

**Numerical check.** All checks are exact. `test_number_of_irreducible_polynomials`: the counts for $p \le 11$ and $p^n < 5000$ against Gauss's formula. `test_field_axioms`: associative, commutative and distributive laws and inverses for all triples in 15 fields with up to 32 elements. `test_the_field_of_aes`: for 256 elements the first irreducible polynomial is $X^8 + X^4 + X^3 + X + 1$, the one of the encryption standard AES, and products agree with the standard: $57 \cdot 13 = \mathrm{fe}$ is printed there (FIPS 197, equation 4.7), $57 \cdot 83 = \mathrm{c1}$ is the sum of its multiples 38, ae and 57 (equation 4.6).

## S14 — The non-zero elements are the powers of one of them

**Statement.** The $q - 1$ non-zero elements form a cyclic group: there is a primitive element $g$ with

$$\{1, g, g^2, \dots, g^{q-2}\} = \mathbb{F}_q \setminus \{0\} .$$

For every divisor $d$ of $q - 1$ there are $\varphi(d)$ elements of order $d$, so there are $\varphi(q-1)$ primitive ones.

![Powers of a primitive element](figures/field-powers.svg)

*Figure: the powers $g^k$ of the smallest primitive element of the field with 256 elements, written as numbers, against $k$ (blue): each number from 1 to 255 appears once, in an order that looks random. The powers of an element of order 15 (red) repeat after 15 steps and stay in 15 rows: with 0 they are the subfield with 16 elements of S15.*

**Assumptions and where they break.** Finite field. The numbers prime to $m$ modulo a composite $m$ need not be cyclic: modulo 8 every one of them has the square 1.

**Proof outline.** In a field $X^d - 1$ has at most $d$ roots. If there is an element of order $d$, its powers are all of them, and $\varphi(d)$ have the order $d$; so there are 0 or $\varphi(d)$ elements of each order $d \mid q-1$. Their sum is $q - 1 = \sum_{d \mid q-1}\varphi(d)$, so 0 never occurs. See Lidl and Niederreiter, theorem 2.8.

**Code.** `gf_order` divides $q - 1$ by its prime factors as long as the power stays 1; `gf_primitive` returns the first element of order $q - 1$; `gf_pow` squares repeatedly.

**Numerical check.** `test_primitive_element_generates_the_field`: in every field with fewer than 5000 elements the powers of the primitive element are all non-zero elements, once each. `test_number_of_elements_of_each_order`: $\varphi(d)$ elements of order $d$ in six fields with up to 1024 elements.

## S15 — The Frobenius map and the subfields

**Statement.** In $\mathbb{F}_q$, $q = p^n$,

$$(a + b)^p = a^p + b^p, \qquad a^q = a ,$$

and $x^{p^d} = x$ has $p^{\gcd(d, n)}$ solutions, which form the subfield with that many elements. So there is one subfield with $p^m$ elements for every $m \mid n$, and no others.

![Elements fixed by powers of the Frobenius map](figures/frobenius.svg)

*Figure: $\log_2$ of the number of solutions of $x^{2^d} = x$ in the field with $2^{12}$ elements, counted (dots) and $\gcd(d, 12)$ (line).*

**Assumptions and where they break.** The exponent must be the characteristic $p$ or a power of it: $(a + b)^2 \ne a^2 + b^2$ in $\mathbb{F}_9$.

**Proof outline.** The binomial coefficients $\binom{p}{k}$, $0 < k < p$, are divisible by $p$. $a^q = a$ follows from S14. The non-zero solutions of $x^{p^d} = x$ are those whose order divides $\gcd(p^d - 1, p^n - 1) = p^{\gcd(d,n)} - 1$. See Lidl and Niederreiter, theorems 1.46 and 2.6.

**Code.** `gf_pow` in `src/field.c`.

**Numerical check.** `test_frobenius_map_and_subfields`: the first law for all pairs and the number of solutions for all $1 \le d \le n$ in five fields with up to 256 elements; $d = n$ is $a^q = a$.

## References

- R. Lidl and H. Niederreiter, *Finite Fields*, 2nd ed., Cambridge University Press 1997, chapters 1 to 3.
- NIST, [*Advanced Encryption Standard*, FIPS 197](https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.197-upd1.pdf), section 4.
