#include <cstdio>
template <class T> struct Box {
    T v;
    Box(T v) : v(v) {}
    template <class U> T add(U u) const { return v + (T)u; }
    template <class U> U as() const { return (U)v; }
    template <class F> void apply(F f) { v = f(v); }
};
struct Wrap {
    int v;
    template <class F> Wrap(F f) : v(f(2)) {}
};
static int twice(int x) { return x * 2; }
int main() {
    Box<int> a(3);
    Box<double> b(1.5);
    printf("%d %g %g %d\n", a.add(2.7), b.add(2), a.as<double>(), b.as<int>());
    int k = 4;
    a.apply([k](int x) { return x * k; });
    a.apply(twice);
    printf("%d\n", a.v);
    Wrap w(twice);
    Wrap u([k](int x) { return x + k; });
    printf("%d %d\n", w.v, u.v);
    return 0;
}
