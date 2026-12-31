#include <stdio.h>
__attribute__((noinline)) unsigned f(int x) { return (signed char)x; }
void h(long v) { printf("%ld\n", v); }
int main(void) { h(f(255)); return 0; }
