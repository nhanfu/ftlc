#include <stdio.h>
struct B { _Bool x : 1; } b;
int main(void) { b.x = 1; printf("%d\n", b.x); return 0; }
