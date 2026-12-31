#include <stdio.h>
namespace m {
struct P { int v; };
template <class T> T mx(T a, T b) { return a > b ? a : b; }
template <class T> struct Box { T v; T get() const { return v; } };
int use() { Box<int> b{4}; return b.get() + mx(1, 2); }
}
template <class T> T twice(T x) { return x + x; }
namespace n { namespace k {
template <class T> struct Pair { T a, b; T sum() const { return a + b + twice(a); } };
} int f() { k::Pair<long> p{1, 2}; return (int)p.sum(); } }
int main() {
    m::Box<double> d{2.5};
    printf("%d %.1f %d %d %d\n", m::mx(3, 4), d.get(), m::use(), n::f(), twice(21));
    n::k::Pair<int> q{3, 4};
    printf("%d\n", q.sum());
    return 0;
}
