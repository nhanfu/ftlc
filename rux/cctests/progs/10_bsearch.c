#include <stdio.h>
#include <stdlib.h>
static int cmp(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;
}
int main(void) {
    int table[] = {1, 3, 5, 7, 9, 11, 13};
    for (int k = 0; k <= 14; k += 3) {
        int *hit = bsearch(&k, table, 7, sizeof table[0], cmp);
        printf("%d -> %s\n", k, hit ? "found" : "missing");
    }
    return 0;
}
