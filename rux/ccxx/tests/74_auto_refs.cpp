#include <cstdio>
#include <utility>
struct Counted {
    int v;
    Counted(int q) : v(q) { printf("c%d ", v); }
    Counted(const Counted &o) : v(o.v) { printf("C%d ", v); }
    Counted(Counted &&o) : v(o.v) { printf("M%d ", v); }
    ~Counted() { printf("d%d ", v); }
};
static Counted make(int n) { return Counted(n); }
static Counted through() {
    auto x = make(4);
    return x;
}
static Counted built() {
    auto x = Counted(9);
    return x;
}
typedef int &IntRef;
static IntRef &&same(IntRef &x) { return static_cast<IntRef &&>(x); }
static void bump(int &s) { s += 10; }
static void say(const char *s) { printf("%s ", s); }
template <class A> void forward_one(A &&a) { bump(std::forward<A>(a)); }
template <class A> void forward_text(A &&a) { say(std::forward<A>(a)); }
int main() {
    {
        auto a = through();
        auto b = built();
        auto c = Counted(5);
        auto d = c;
        auto e = make(6);
        printf("| %d %d %d %d %d\n", a.v, b.v, c.v, d.v, e.v);
    }
    printf("\n");
    int x = 1;
    same(x) = 2;
    forward_one(x);
    forward_text("text");
    printf("%d\n", x);
    return 0;
}
