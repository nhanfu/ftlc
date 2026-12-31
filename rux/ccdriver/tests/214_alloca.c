#include <stdio.h>
#include <string.h>
#include <alloca.h>
static void f(int n) {
    char *p = alloca(n + 1);
    memset(p, 'a', n); p[n] = 0;
    int *q = __builtin_alloca(n * sizeof *q);
    for (int i = 0; i < n; i++) q[i] = i;
    printf("%s %d %d %d\n", p, q[n - 1], (int)((unsigned long)p % 16), (int)((unsigned long)q % 16));
}
int main(void) { f(5); f(40); for (int i = 1; i < 4; i++) f(i); return 0; }
