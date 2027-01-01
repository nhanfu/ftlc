#include <stdio.h>
struct V {
    int x, y;
    V() = default;
    V(int a, int b) : x(a), y(b) {}
    V(const V &) = default;
    V &operator=(const V &) = default;
    ~V() = default;
    bool operator==(const V &) const = default;
};
struct I {
    int k;
    bool operator==(const I &) const = default;
};
struct W {
    I i;
    double d;
    friend bool operator==(const W &, const W &) = default;
};
struct U {
    int x;
    bool operator==(const U &o) const { return x == o.x; }
};
struct B {
    virtual ~B() = default;
    virtual int f() { return 1; }
};
struct D : B {
    int f() override { return 2; }
};
int main() {
    V a{1, 2}, b{1, 2}, c{1, 3}, d;
    d = c;
    V e = d;
    printf("%d%d%d%d %d%d\n", a == b, a != b, a == c, a != c, e.x, e.y);
    W p{{1}, 2.5}, q{{1}, 2.5};
    printf("%d", p == q);
    q.i.k = 3;
    printf("%d%d\n", p == q, p != q);
    U m{1}, n{2};
    printf("%d%d\n", m == n, m != n);
    B *o = new D;
    printf("%d\n", o->f());
    delete o;
    return 0;
}
