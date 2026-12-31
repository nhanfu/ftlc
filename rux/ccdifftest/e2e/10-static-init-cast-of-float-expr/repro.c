#include <stdio.h>
int w = (int)(1.0 + 2.0);
static int z = (int)(3.9 * 2);
long l = (long)(1e3 / 8);
int main(void) { printf("%d %d %ld\n", w, z, l); return 0; }
