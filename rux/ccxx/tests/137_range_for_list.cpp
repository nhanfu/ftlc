// Range-for over a brace list whose values are not constants: scalars, strings and objects with destructors,
// temporaries, and jumps out of the loop.
#include <cstdio>
#include <initializer_list>
#include <string>
#include <utility>
static int live;
struct T {
    int v;
    T(int x) : v(x) { live++; }
    T(const T &o) : v(o.v) { live++; }
    ~T() { live--; printf("~%d ", v); }
};
struct P {
    int a;
};
struct A { int v; };
struct D { int v; ~D() { printf("~D%d ", v); } };
static int first(int k) {
    for (int x : {k, k * 2, k * 3})
        if (x > k) return x;
    return 0;
}
static int stop(const std::string &a, const std::string &b) {
    int n = 0;
    for (const std::string &s : {a, b, std::string("zz")}) {
        if (s == "b") break;
        n += (int)s.size();
    }
    return n;
}
template <class U> U sum(U a, U b) { U s = 0; for (U x : {a, b, a}) s += x; return s; }
static void scalars() {
    printf("%d %d %ld\n", first(5), stop("aaa", "b"), sum<long>(2, 3));
    T t(7);
    for (const T &x : {t, T(8)}) printf("%d ", x.v);
    printf("| live %d\n", live);
    A one{4};
    for (auto a : {one, A{6}}) printf("%d ", a.v);
    for (const D &d : {D{1}, D{2}}) printf("%d ", d.v);
    printf("\n");
    for (const char *s : {"x", "yy", "zzz"})
        for (char c : {s[0], '!'}) printf("%c", c);
    printf("\n");
    double d = 2.5;
    for (auto v : {d, d * 2}) printf("%.1f ", v);
    for (long v : {'a', 'b'}) printf("%ld ", v);
    printf("\n");
}
static int len(const std::string &s) { return (int)s.size(); }
static std::string twice(const std::string &s) { return s + s; }
static void temporaries() {
    std::string a("ab"), b("c");
    for (const std::string &s : {a + b, twice(a), std::string(b + "d")}) printf("%s ", s.c_str());
    printf("\n");
    for (int n : {len(a + "x"), len(std::string("yy")), (int)twice(b).size()}) printf("%d ", n);
    printf("\n");
    int k = 0;
    if (a.size() > 1)
        for (int n : {len(twice(a)), len(a)}) k = k * 10 + n;
    printf("%d\n", k);
    for (int i = 0; i < 3; i++)
        for (const std::string &s : {std::string((size_t)i + 1, 'x')}) printf("%s.", s.c_str());
    printf("\n");
}
struct U {
    int v;
    U(int x) : v(x) {}
    U(const U &o) : v(o.v + 100) {}
    ~U() { printf("~%d ", v); }
};
static int leave(int stop) {
    for (const U &x : {U(1), U(2), U(3)}) {
        if (x.v == stop) return x.v * 10;
        if (x.v == 1) continue;
        printf("see %d | ", x.v);
    }
    printf("after | ");
    return 0;
}
static void once() {
    U a(5);
    for (const U &x : {a, a}) {
        U inner(x.v + 1);
        break;
    }
    printf("| ");
}
static std::string joined(const std::string &a) { return a + "!"; }
static void headers() {
    for (P p : {P{1}, P{2}})
        printf("%d", p.a);
    printf(" ");
    for (auto p : {P{3}, P{4}}) {
        int t = p.a;
        printf("%d", t);
    }
    printf(" ");
    for (const D &d : {D{1}, D{2}}) {
        D inner{d.v + 10};
    }
    printf("\n");
    for (char c : joined(std::string("xy") + "z")) {
        std::string one(1, c);
        printf("%s.", one.c_str());
    }
    printf("\n");
}
int main() {
    scalars();
    temporaries();
    headers();
    printf("= %d\n", leave(2));
    printf("= %d\n", leave(9));
    once();
    printf("\n");
    for (int i = 0; i < 2; i++) {
        for (const U &x : {U(i)}) printf("[%d] ", x.v);
    }
    printf("\n");
    return 0;
}
