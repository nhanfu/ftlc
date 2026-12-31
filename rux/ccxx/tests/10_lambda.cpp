#include <stdio.h>

struct P { int a, b; };

struct C {
    int n = 5;
    int twice() const { return n * 2; }
    int run() {
        auto h = [this](int x) { n += x; return n * 2; };
        int r = h(1);
        int s = [=] { return n + twice(); }();
        return r + s;
    }
};

int apply(int (*f)(int, int), int a, int b) { return f(a, b); }

int main() {
    auto inc = [](int a) { return a + 1; };
    printf("%d %d\n", inc(1), apply([](int a, int b) { return a * b; }, 3, 4));
    printf("%d\n", [] { return 7; }());

    int k = 3, m = 4;
    auto byref = [&](int a) { k += a; return k; };
    auto byval = [=](int a) { return k * a + m; };
    int s = byref(2);
    k = 100;
    printf("%d %d %d\n", s, k, byval(2));

    int total = 0;
    auto add = [&total](int x) mutable { total += x; };
    for (int i = 0; i < 5; ++i) add(i);
    auto copy = [total]() mutable { return ++total; };
    int c1 = copy();
    int c2 = copy();
    printf("%d %d %d\n", total, c1, c2);

    const int N = 4;
    int v[4] = {1, 2, 3, 4};
    int *p = v;
    auto sum = [p]() -> long {
        long acc = 0;
        for (int i = 0; i < N; ++i) acc += p[i];
        return acc;
    };
    auto mag = [](int a) { if (a > 0) return a; return -a; };
    printf("%ld %d\n", sum(), mag(-5));

    P ps[3] = {{3, 1}, {1, 2}, {2, 3}};
    int key = 0;
    auto less = [](const P &x, const P &y) { return x.a < y.a; };
    auto byb = [&](const P &x) { key += x.b; };
    for (auto &q : ps) byb(q);
    printf("%d %d %d\n", less(ps[0], ps[1]), less(ps[1], ps[2]), key);

    auto outer = [&](int x) {
        auto inner = [&](int y) { key += y; return key; };
        return inner(x) * 2;
    };
    printf("%d %d\n", outer(1), key);

    C c;
    int r = c.run();
    printf("%d %d\n", r, c.n);

    P src{8, 9};
    auto dup = src;
    auto [a, b] = dup;
    auto &[x, y] = src;
    x = 1;
    printf("%d %d %d %d %d\n", a, b, src.a, dup.a, y);
    return 0;
}
