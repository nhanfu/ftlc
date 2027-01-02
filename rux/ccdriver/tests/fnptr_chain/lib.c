#include <stdio.h>
typedef int (*fn)(int);
static int b1(int x) { return x * 100; }
fn mine = b1;
void take(fn f) { printf("%d %d\n", f ? f(10) : -1, mine(1)); }
