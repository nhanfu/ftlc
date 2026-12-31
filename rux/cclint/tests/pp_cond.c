/* conditionals, a long macro and the predefined names */
#ifndef GUARD_H
#define GUARD_H 1
#endif
#include <stdio.h>
#define WIDTH 8
#if WIDTH > 4 && defined(GUARD_H)
#define MASK 0xff
#else
#define MASK 0
#endif
#ifdef NOPE
this is not C
#endif
#define STEP(p, n)          \
    do {                    \
        (p) = (p) + (n);    \
    } while (0)
#define UNUSED_HERE int never
static int table[WIDTH];
int f(int x) {
    UNUSED_HERE;
    STEP(x, 1);
#if defined(__x86_64__)
    int only_here;
#endif
    table[WIDTH] = MASK;
    table[x] = __LINE__;
    int y = x
        + MASK; /* a comment */ int z;
    printf("%s\n", __FILE__);
    printf("%ld\n", __LINE__);
    return y == y;
}
