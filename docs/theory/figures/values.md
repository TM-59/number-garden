# Measured values

Written by `make theory-figs` (tests/theory_figs.c); do not edit by hand.

Primes counted by the sieve up to 10^8; li(x) by Ramanujan's series.

| Figure | Point | Value |
|---|---|---|
| li | x = 1.4513692348833811 (Soldner) | li = 1.110e-16 |
| li | x = 2 | li = 1.0451637801174927 |
| ratio | x = 10^1 | pi = 4, li = 6.1656, li - pi = 2.1656, pi / li = 0.648760919, pi ln x / x = 0.921034037 |
| ratio | x = 10^2 | pi = 25, li = 30.1261, li - pi = 5.1261, pi / li = 0.829844072, pi ln x / x = 1.151292546 |
| ratio | x = 10^3 | pi = 168, li = 177.6097, li - pi = 9.6097, pi / li = 0.945894508, pi ln x / x = 1.160502887 |
| ratio | x = 10^4 | pi = 1229, li = 1246.1372, li - pi = 17.1372, pi / li = 0.986247730, pi ln x / x = 1.131950832 |
| ratio | x = 10^5 | pi = 9592, li = 9629.8090, li - pi = 37.8090, pi / li = 0.996073754, pi ln x / x = 1.104319811 |
| ratio | x = 10^6 | pi = 78498, li = 78627.5492, li - pi = 129.5492, pi / li = 0.998352369, pi ln x / x = 1.084489948 |
| ratio | x = 10^7 | pi = 664579, li = 664918.4050, li - pi = 339.4050, pi / li = 0.999489554, pi ln x / x = 1.071174789 |
| ratio | x = 10^8 | pi = 5761455, li = 5762209.3754, li - pi = 754.3754, pi / li = 0.999869082, pi ln x / x = 1.061299232 |
| bounds | largest pi(p) ln p / p over all primes | 1.255058713 at p = 113 (bound 1.25506) |
| bounds | smallest (pi(p) - 1) ln p / p over primes p >= 19 | 1.045022844 at p = 29 (bound 1) |
| bounds | smallest li(p) - pi(p) over all primes | 0.045164 at p = 2 (bound 0) |
| bounds | largest (li(p) - pi(p) + 1) / (sqrt(p) ln p / (8 pi)) over primes p > 2657 | 0.979675 at p = 2659 (bound 1) |
| pseudoprimes | x = 10 | 4 primes, 0 pseudoprimes, 0 strong, 0 Carmichael |
| pseudoprimes | x = 100 | 25 primes, 0 pseudoprimes, 0 strong, 0 Carmichael |
| pseudoprimes | x = 1000 | 168 primes, 3 pseudoprimes, 0 strong, 1 Carmichael |
| pseudoprimes | x = 10000 | 1229 primes, 22 pseudoprimes, 5 strong, 7 Carmichael |
| pseudoprimes | x = 100000 | 9592 primes, 78 pseudoprimes, 16 strong, 16 Carmichael |
| pseudoprimes | x = 1000000 | 78498 primes, 245 pseudoprimes, 46 strong, 43 Carmichael |
| pseudoprimes | x = 10000000 | 664579 primes, 750 pseudoprimes, 162 strong, 105 Carmichael |
| liars | n = 15 | 2 liars, a quarter of phi(n) = 8 |
| liars | n = 91 | 18 liars, a quarter of phi(n) = 72 |
| liars | n = 703 | 162 liars, a quarter of phi(n) = 648 |
| liars | n = 1891 | 450 liars, a quarter of phi(n) = 1800 |
| strong-bases | first 1 prime bases | smallest composite that passes 2047 |
| strong-bases | first 2 prime bases | smallest composite that passes 1373653 |
| strong-bases | first 3 prime bases | smallest composite that passes 25326001 |
| crt-grid | residues modulo 7 and 9 | 63 of 63 places filled, once each |
| crt-share | moduli 12 and 6 | 12 of 72 systems solvable, gcd 6 |
| crt-share | moduli 12 and 7 | 84 of 84 systems solvable, gcd 1 |
| crt-share | moduli 12 and 8 | 24 of 96 systems solvable, gcd 4 |
| crt-share | moduli 12 and 9 | 36 of 108 systems solvable, gcd 3 |
| crt-share | moduli 12 and 12 | 12 of 144 systems solvable, gcd 12 |
| crt-share | moduli 12 and 18 | 36 of 216 systems solvable, gcd 6 |
| crt-share | moduli 12 and 24 | 24 of 288 systems solvable, gcd 12 |
| crt-share | moduli 12 and 30 | 60 of 360 systems solvable, gcd 6 |
| crt-share | moduli 12 and 36 | 36 of 432 systems solvable, gcd 12 |
| squares | p = 3 | 1 of 2 residues are squares |
| squares | p = 5 | 2 of 4 residues are squares |
| squares | p = 7 | 3 of 6 residues are squares |
| squares | p = 11 | 5 of 10 residues are squares |
| squares | p = 13 | 6 of 12 residues are squares |
| squares | p = 17 | 8 of 16 residues are squares |
| squares | p = 19 | 9 of 18 residues are squares |
| squares | p = 23 | 11 of 22 residues are squares |
| squares | p = 29 | 14 of 28 residues are squares |
| reciprocity | odd primes below 120 | 262 symbols (p/q) = 1 with (q/p) = 1, 105 with (q/p) = -1 |
| jacobi-share | n = 11 | 5 residues with symbol 1, 5 of them squares |
| jacobi-share | n = 15 | 4 residues with symbol 1, 2 of them squares |
| jacobi-share | n = 105 | 24 residues with symbol 1, 6 of them squares |
| irreducible | p = 2, n = 13 | 630 of 8192 polynomials, formula 630 |
| irreducible | p = 2, n = 14 | 1161 of 16384 polynomials, formula 1161 |
| irreducible | p = 3, n = 8 | 810 of 6561 polynomials, formula 810 |
| irreducible | p = 3, n = 9 | 2184 of 19683 polynomials, formula 2184 |
| irreducible | p = 5, n = 5 | 624 of 3125 polynomials, formula 624 |
| irreducible | p = 5, n = 6 | 2580 of 15625 polynomials, formula 2580 |
| field-powers | 256 elements | primitive element 3 of order 255; its 17th power 225 of order 15 |
| frobenius | 4096 elements, d = 1 | 2 solutions |
| frobenius | 4096 elements, d = 2 | 4 solutions |
| frobenius | 4096 elements, d = 3 | 8 solutions |
| frobenius | 4096 elements, d = 4 | 16 solutions |
| frobenius | 4096 elements, d = 5 | 2 solutions |
| frobenius | 4096 elements, d = 6 | 64 solutions |
| frobenius | 4096 elements, d = 7 | 2 solutions |
| frobenius | 4096 elements, d = 8 | 16 solutions |
| frobenius | 4096 elements, d = 9 | 8 solutions |
| frobenius | 4096 elements, d = 10 | 4 solutions |
| frobenius | 4096 elements, d = 11 | 2 solutions |
| frobenius | 4096 elements, d = 12 | 4096 solutions |
| burnside-fixed | turn by 0 of 12 | 4096 of 4096 strings unchanged |
| burnside-fixed | turn by 1 of 12 | 2 of 4096 strings unchanged |
| burnside-fixed | turn by 2 of 12 | 4 of 4096 strings unchanged |
| burnside-fixed | turn by 3 of 12 | 8 of 4096 strings unchanged |
| burnside-fixed | turn by 4 of 12 | 16 of 4096 strings unchanged |
| burnside-fixed | turn by 5 of 12 | 2 of 4096 strings unchanged |
| burnside-fixed | turn by 6 of 12 | 64 of 4096 strings unchanged |
| burnside-fixed | turn by 7 of 12 | 2 of 4096 strings unchanged |
| burnside-fixed | turn by 8 of 12 | 16 of 4096 strings unchanged |
| burnside-fixed | turn by 9 of 12 | 8 of 4096 strings unchanged |
| burnside-fixed | turn by 10 of 12 | 4 of 4096 strings unchanged |
| burnside-fixed | turn by 11 of 12 | 2 of 4096 strings unchanged |
| necklaces | n = 6, k = 2 | 14 necklaces, 13 bracelets counted; formulas 14, 13 |
| necklaces | n = 15, k = 2 | 2192 necklaces, 1224 bracelets counted; formulas 2192, 1224 |
| necklaces | n = 16, k = 2 | 4116 necklaces, 2250 bracelets counted; formulas 4116, 2250 |
| necklaces | n = 6, k = 3 | 130 necklaces, 92 bracelets counted; formulas 130, 92 |
| necklaces | n = 9, k = 3 | 2195 necklaces, 1219 bracelets counted; formulas 2195, 1219 |
| necklaces | n = 10, k = 3 | 5934 necklaces, 3210 bracelets counted; formulas 5934, 3210 |
| cube | 6 faces, k = 2 | 10 counted, 10 by the lemma |
| cube | 6 faces, k = 3 | 57 counted, 57 by the lemma |
| cube | 12 edges, k = 2 | 218 counted, 218 by the lemma |
| cube | 12 edges, k = 3 | 22815 counted, 22815 by the lemma |
| cube | 8 corners, k = 2 | 23 counted, 23 by the lemma |
| cube | 8 corners, k = 3 | 333 counted, 333 by the lemma |
