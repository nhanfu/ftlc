/* small integers that once were function ids must stay integers, whatever the optimiser makes of them */
#include <stdio.h>

static unsigned gsink;
static int f1(int a) { return a + 1; }
static int f2(int a) { return a + 2; }
static int f3(int a) { return a + 3; }

static long pick(int p) {
    int (*fp)(int) = (gsink & 1) ? f1 : f2;
    gsink += fp(p);
    if (p) return 18;
    return 16;
}

static long pick2(int p) {
    long v = p ? 17 : 19;
    long w = p > 3 ? 20 : 21;
    return v * 100 + w;
}

int main(void) {
    int (*fp)(int) = f3;
    for (int i = 0; i < 8; i++) printf("%ld %ld %d\n", pick(i), pick2(i), fp(i));
    printf("%u %d\n", gsink, f1(16) + f2(17) + f3(18));
    return 0;
}
