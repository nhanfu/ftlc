#include <stdio.h>
#include <stdlib.h>
struct rec { int key; char tag; };
static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}
static int cmp_rec(const void *a, const void *b) {
    const struct rec *x = a, *y = b;
    return x->key - y->key;
}
int main(void) {
    int v[] = {42, -7, 19, 0, 88, 3, -100, 19};
    qsort(v, sizeof v / sizeof v[0], sizeof v[0], cmp_int);
    for (unsigned i = 0; i < sizeof v / sizeof v[0]; i++) printf("%d ", v[i]);
    putchar('\n');
    struct rec r[] = {{3, 'c'}, {1, 'a'}, {2, 'b'}};
    qsort(r, 3, sizeof r[0], cmp_rec);
    for (int i = 0; i < 3; i++) printf("%d%c ", r[i].key, r[i].tag);
    putchar('\n');
    return 0;
}
