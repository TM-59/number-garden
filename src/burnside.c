/* Stub: every answer is wrong until the model is written. */
#include "burnside.h"

int group_generate(const int *generators, int count, int n, int *elements, int most)
{
    (void)generators, (void)count, (void)n, (void)elements, (void)most;
    return -2;
}

long fixed_colourings(const int *g, int n, int k)
{
    (void)g, (void)n, (void)k;
    return -1;
}

long count_orbits(const int *elements, int order, int n, int k)
{
    (void)elements, (void)order, (void)n, (void)k;
    return -1;
}

int cube_group(int kind, int *elements, int *n)
{
    (void)kind, (void)elements;
    *n = 0;
    return -2;
}

long necklaces(int n, int k)
{
    (void)n, (void)k;
    return -1;
}

long bracelets(int n, int k)
{
    (void)n, (void)k;
    return -1;
}
