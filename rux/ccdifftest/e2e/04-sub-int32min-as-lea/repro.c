#include <stdio.h>
long g = 5;
int main(void) { printf("%ld\n", g - (-2147483647 - 1)); return 0; }
