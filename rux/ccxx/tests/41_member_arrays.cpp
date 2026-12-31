#include <stdio.h>
class C {
public:
    enum Op : unsigned char { A, B };
    enum { K = 3 };
    int f(Op o) { switch (o) { case A: return 1; case B: return 2; } return 0; }
    struct I { int a; } item;
    int a[K];
};
struct D : C {};
struct H {
    struct E { char key[12]; int val; bool used; } e[20] = {};
    struct G { int v; int w; } g[3] = {{1, 2}, {3, 4}};
    int n = 1;
};
struct F { int v; int w; F() : v(3), w(4) {} };
struct J { F e[2] = {}; F f[2]; };
int main() {
    C c{};
    C::Op x = C::A;
    printf("%d %d %d %d %d\n", c.f(C::B), c.f(x), C::K, D::K, c.item.a);
    H h;
    printf("%d %d %d %d %d %d\n", h.e[19].val, h.e[1].key[3], h.g[0].w, h.g[1].v, h.g[2].w, h.n);
    J j;
    printf("%d %d\n", j.e[1].w, j.f[1].v);
    return 0;
}
