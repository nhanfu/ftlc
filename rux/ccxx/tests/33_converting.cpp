#include <stdio.h>
struct S {
    int n;
    S(int v) : n(v) { printf("S%d ", n); }
    S(const char *) : n(9) {}
    S(const S &o) : n(o.n) { printf("copy "); }
};
struct E { int n; explicit E(int v) : n(v) {} };
int pick(const E &) { return 1; }
int pick(double) { return 2; }
void f(S s) { printf("f%d ", s.n); }
void g(const S &s) { printf("g%d ", s.n); }
S make() { return 3; }
int main() {
    S a = 5;
    S b = "x";
    S c = a;
    f(7);
    f(c);
    g(4);
    S d = make();
    d = 8;
    printf("| %d %d %d %d\n", b.n, c.n, d.n, pick(1));
    return 0;
}
