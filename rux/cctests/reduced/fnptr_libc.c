#include <stdlib.h>
int cmp(const void *a, const void *b) { return 0; }
int main(void) { int v[2] = {1, 2}; qsort(v, 2, sizeof v[0], cmp); return 7; }
