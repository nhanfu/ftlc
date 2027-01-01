#include <stdio.h>
struct F {
    int a : 4;
    int : 4;
    unsigned b : 1;
    int c;
    F() : a(-3), b(1), c(7) {}
    void bump() {
        a++;
        b++;
    }
};
template <class T> void third(const T (&a)[3]) { printf("%d\n", (int)a[2]); }
template <class T, int N> int total(const T (&a)[N]) {
    int s = 0;
    for (int i = 0; i < N; i++)
        s += a[i];
    return s;
}
void fill(int (&a)[4]) {
    a[0] = 10;
    for (int x : a)
        printf("%d,", x);
    printf("%d\n", (int)sizeof a);
}
struct Box {
    double v = 2.5;
    template <class T> T get(int k) { return T(v * k); }
};
struct P {
    double d;
};
int g = 4;
int main() {
    F f;
    f.bump();
    printf("%d %d %d %d\n", f.a, (int)f.b, f.c, (int)sizeof(F));
    F h = f;
    h.a = 100;
    printf("%d %d\n", h.a, h.a + 1);
    int v[3] = {1, 2, 3};
    third(v);
    int w[4] = {1, 2, 3, 4};
    fill(w);
    double d[2] = {1.5, 2};
    printf("%d %d\n", total(w), (int)total(d));
    Box b;
    Box *p = &b;
    printf("%d %.1f %d %d\n", p->get<int>(3), b.get<double>(2), b.get<int>(1), b.v < 3);
    int x = 1;
    const auto &r = g;
    const auto z = x * 2;
    decltype(x) y = 2;
    P q{2.5};
    decltype(q.d) e = q.d * 2;
    int &s = x;
    decltype(s) t = x;
    t = 9;
    printf("%d %d %d %.1f %d\n", x + y, r, z, e, x);
    return 0;
}
