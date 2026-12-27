/* Counting colourings up to symmetry. Theory: docs/theory/06-burnside.md.
 * A permutation of the places 0 to n - 1 is an array g with place i moved to g[i]; a group is a list
 * of such arrays one after the other. */
#ifndef BURNSIDE_H
#define BURNSIDE_H

enum { GROUP_PLACES = 16 };

/* Write all products of the count generators to elements, the identity first, room for most
 * permutations. Returns the order of the group, or -1 when it exceeds most or n > GROUP_PLACES. */
int group_generate(const int *generators, int count, int n, int *elements, int most);

/* The colourings of n places with k colours that a permutation leaves as they are: k^cycles. */
long fixed_colourings(const int *g, int n, int k);

/* The colourings with k colours up to the group: the mean of the fixed colourings. */
long count_orbits(const int *elements, int order, int n, int k);

/* The 24 rotations of the cube as permutations of its 6 faces (kind 1), 12 edges (kind 2) or 8
 * corners (kind 3). elements has room for 24 * 12 numbers; *n receives the number of places.
 * Returns 24, or -1 for another kind. */
int cube_group(int kind, int *elements, int *n);

/* Necklaces of n beads in k colours, up to turning. */
long necklaces(int n, int k);

/* Bracelets of n beads in k colours, up to turning and turning over. */
long bracelets(int n, int k);

#endif
