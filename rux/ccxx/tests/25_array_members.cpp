#include <stdio.h>
struct S { int n; S(int v = 3) : n(v) { printf("+%d ", n); } ~S() { printf("~%d ", n); } };
struct H { S a[2]; };
struct K { int k; S a[2]; K() : k(1) { printf("K "); } ~K() { printf("~K "); } };
int main() {
    H h;
    h.a[0].n = 5;
    printf("%d ", h.a[1].n);
    H *q = new H;
    delete q;
    printf("| ");
    K k;
    printf("%d ", k.a[1].n + k.k);
    S *p = new S[2];
    p[0].n = 7;
    delete[] p;
    printf("| ");
    return 0;
}
