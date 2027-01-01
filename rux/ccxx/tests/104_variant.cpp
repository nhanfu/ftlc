#include <cstdio>
#include <string>
#include <variant>
struct S {
    int x;
    S(int x) : x(x) {}
    ~S() {}
};
struct V {
    int y;
    V(const S &a) : y(a.x + 1) {}
};
static int f(V v) { return v.y; }
static V g() { return S(7); }
struct H {
    V v;
    H() : v(S(9)) {}
};
struct P {
    void operator()(int x) const { printf("int %d\n", x); }
    void operator()(const std::string &s) const { printf("str %s\n", s.c_str()); }
};
using Num = std::variant<int, double, char>;
struct AsDouble {
    double operator()(int x) const { return x; }
    double operator()(double x) const { return x; }
    double operator()(char x) const { return x; }
};
static double as_double(const Num &n) { return std::visit(AsDouble{}, n); }
int main() {
    V v = S(4);
    V w = g();
    H h;
    V arr[2] = {S(1), S(2)};
    printf("%d %d %d %d %d %d\n", v.y, f(S(5)), w.y, h.v.y, arr[0].y, arr[1].y);

    std::variant<int, std::string> a = 3;
    std::visit(P{}, a);
    a = std::string("hi");
    std::visit(P{}, a);
    printf("%zu %d %d\n", a.index(), std::holds_alternative<std::string>(a), std::holds_alternative<int>(a));
    if (auto p = std::get_if<std::string>(&a)) printf("%s %s\n", p->c_str(), std::get<1>(a).c_str());
    std::variant<int, std::string> b = a;
    a = 10;
    printf("%d %s\n", std::get<int>(a), std::get<std::string>(b).c_str());
    try {
        std::get<std::string>(a);
    } catch (const std::bad_variant_access &e) {
        printf("bad access\n");
    }
    std::variant<int, S> c = S(4);
    printf("%d %d\n", std::holds_alternative<S>(c), std::get<S>(c).x);
    Num n = 'A';
    printf("%.1f %zu\n", as_double(n), n.index());
    n = 2.5;
    printf("%.1f %zu\n", as_double(n), n.index());
}
