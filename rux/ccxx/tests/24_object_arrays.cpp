#include <stdio.h>
struct S { int n; S(int v = 0) : n(v) { printf("+%d ", n); } ~S() { printf("~%d ", n); } };
struct T { int n = 4; };
int main() {
    {
        S a[3];
        a[1].n = 5;
    }
    printf("| ");
    {
        S b[] = {S(1), 2, {3}};
        printf("%d %zu ", b[1].n, sizeof(b) / sizeof(b[0]));
    }
    printf("| ");
    {
        S c[4] = {S(7)};
        S d(9);
        S e[2] = {d, S(8)};
    }
    printf("| ");
    T t[3];
    printf("%d ", t[2].n);
    for (int i = 0; i < 2; i++) { S f[1]; if (i == 0) continue; break; }
    printf("\n");
    return 0;
}
