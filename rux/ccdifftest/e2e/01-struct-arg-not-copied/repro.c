#include <stdio.h>
struct S { int a[5]; };
struct S g;
int f(struct S x, int y) { x.a[0] = 5; return y; }
int one(void) { return 1; }
int main(void) { f(g, one()); printf("%d\n", g.a[0]); return 0; }
