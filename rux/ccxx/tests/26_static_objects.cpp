#include <stdio.h>
struct S { int n; S(int v) : n(v) { printf("+%d ", n); } ~S() { printf("~%d ", n); } };
S &get() { static S s(5); return s; }
struct E final { int n; };
struct G { G() { printf("G "); } ~G() { printf("~G "); } } g;
S a(1);
S b[] = {S(2), S(3)};
struct B { virtual int f() { return 1; } };
struct D final : B { int f() final { return 2; } };
int main() {
    printf("m ");
    get().n++;
    get().n++;
    E e{1};
    D d;
    B *p = &d;
    printf("%d %d %d %d\n", get().n, e.n, p->f(), b[1].n);
    return 0;
}
