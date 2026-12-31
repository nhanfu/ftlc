#include <stdio.h>
struct A { static void inc() { printf("a"); } };
struct B { static void inc() { printf("b"); } };
namespace a { int f() { return 1; } }
namespace b { int f() { return 2; } }
int f();
namespace p::q {
int g(int);
int h() { return g(1); }
struct S { int f(); };
}
int p::q::g(int v) { return v + 10; }
int p::q::S::f() { return 4; }
struct V { mutable int hits = 0; int get() const { hits++; return hits; } };
template <class T> struct Counter {
    static int n;
    static void inc() { ++n; }
};
template <class T> int Counter<T>::n = 0;
struct N { int v; N *next; };
int main() {
    A::inc();
    B::inc();
    p::q::S s;
    printf(" %d%d%d %d %d\n", a::f(), b::f(), f(), p::q::h(), s.f());
    const V v;
    v.get();
    Counter<int>::inc();
    Counter<int>::inc();
    Counter<char>::inc();
    N x{1, nullptr}, y{2, &x};
    int c = 0;
    for (auto *it = &y; it; it = it->next) c = c * 10 + it->v;
    for (auto i = 0; i < 3; i++) c += i;
    printf("%d %d %d %d\n", v.get(), Counter<int>::n, Counter<char>::n, c);
    return 0;
}
int f() { return 3; }
