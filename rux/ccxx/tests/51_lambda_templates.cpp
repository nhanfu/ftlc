#include <stdio.h>
template <class F> int apply(F f, int x) { return f(x); }
template <class F> int twice(F f, int x) { return apply(f, apply(f, x)); }
template <class T, class Cmp> void sort(T *a, int n, Cmp less) {
    for (int i = 1; i < n; i++)
        for (int j = i; j > 0 && less(a[j], a[j - 1]); j--) {
            T t = a[j];
            a[j] = a[j - 1];
            a[j - 1] = t;
        }
}
template <class F> void each(int n, F f) {
    for (int i = 0; i < n; i++)
        f(i);
}
template <class F> void visit(const F &f) { f(7); }
template <class F> void forward_to(F &&f) { f(7); }
template <class T> void inc(T &&x) { x++; }
void add(int &x, int y) { x += y; }
template <class... A> void add_all(A &&...a) { (add(a, 1), ...); }

struct Add {
    int k = 1;
    void operator()(int v) const { printf("add %d\n", v + k); }
};
void call(const Add &f) { f(7); }

struct C {
    int n = 0;
    void go() {
        each(3, [this](int i) { n += i; });
        each(2, [=](int) { n += 10; });
    }
};

namespace app {
template <class F> int fold(int n, int z, F f) {
    for (int i = 0; i < n; i++)
        z = f(z, i);
    return z;
}
void go() {
    int m = 2;
    printf("%d\n", fold(4, 0, [m](int a, int b) { return a + b * m; }));
}
}

int main() {
    int k = 3;
    int t = twice([k](int a) { return a * k; }, 5);
    int u = apply([&k](int a) { k++; return a + k; }, 1);
    printf("%d %d %d\n", t, u, k);
    int v[] = {3, 1, 2, 5, 4};
    int sign = -1;
    sort(v, 5, [sign](int a, int b) { return a * sign < b * sign; });
    for (int x : v)
        printf("%d", x);
    printf("\n");
    int s = 0;
    auto g = [&s](int i) { s += i; };
    each(5, g);
    visit(g);
    forward_to(g);
    forward_to([&](int i) { s += i; });
    visit([](int i) { printf("plain %d\n", i); });
    printf("%d\n", s);
    int a = 1, b = 2;
    inc(a);
    inc(5);
    add_all(a, b);
    printf("%d %d\n", a, b);
    call(Add());
    Add one;
    Add &r = one;
    r(1);
    call(one);
    C c;
    c.go();
    printf("%d\n", c.n);
    app::go();
    return 0;
}
