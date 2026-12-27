/* Quadratic residues, the Legendre and the Jacobi symbol. Theory: docs/theory/04-reciprocity.md. */
#ifndef RECIPROCITY_H
#define RECIPROCITY_H

#include <stdint.h>

/* The Legendre symbol (a / p) for an odd prime p by Euler's criterion: 1 when a is a non-zero square
 * modulo p, -1 when it is not a square, 0 when p divides a. */
int legendre(uint64_t a, uint64_t p);

/* The Jacobi symbol (a / n) for odd n >= 1 by the law of quadratic reciprocity, without factoring n.
 * Equal to the Legendre symbol when n is prime. */
int jacobi(uint64_t a, uint64_t n);

#endif
