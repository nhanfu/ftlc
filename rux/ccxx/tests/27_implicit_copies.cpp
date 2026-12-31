#include <stdio.h>
struct Str {
    int n;
    Str(int v = 0) : n(v) {}
    Str(const Str &o) : n(o.n) { printf("copy "); }
    Str(Str &&o) : n(o.n) { o.n = -1; printf("move "); }
    Str &operator=(const Str &o) { n = o.n; printf("assign "); return *this; }
    ~Str() { printf("~%d ", n); }
};
struct Named { int n; Named(int v) : n(v) {} Named(const Named &o) : n(o.n) { printf("ncopy "); } };
struct W { Str s; int k; };
struct V { Str s[2]; Named m{7}; };
void f(W w) { printf("f%d%d ", w.s.n, w.k); }
struct Base { Str s; virtual int id() const { return 1; } };
struct Der : Base { int k = 2; int id() const override { return k; } };
int main() {
    W a;
    a.s.n = 1;
    a.k = 2;
    W b = a;
    W c;
    c = b;
    f(a);
    printf("| %d%d ", c.s.n, c.k);
    V v;
    V u = v;
    printf("| %d ", u.m.n);
    Der d;
    d.s.n = 5;
    Der e = d;
    Base *p = &e;
    printf("| %d %d\n", p->id(), e.s.n);
    return 0;
}
