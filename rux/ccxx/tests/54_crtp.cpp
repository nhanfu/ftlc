#include <stdio.h>
template <class D> struct Shape {
    int area() { return static_cast<D *>(this)->w() * 2; }
    int twice() { return area() + area(); }
};
struct Sq : Shape<Sq> {
    int s;
    Sq(int s) : s(s) {}
    int w() { return s; }
};
template <typename Derived> class Base {
public:
    void hello() const { printf("%s %d,", static_cast<const Derived *>(this)->name(), n); }
    int n = 7;
};
class A : public Base<A> {
public:
    const char *name() const { return "A"; }
};
class B : public Base<B> {
public:
    const char *name() const { return "B"; }
};
template <class T> void greet(const Base<T> &b) { b.hello(); }
template <class T> struct Holder { T v; };
struct IntHolder : Holder<int> {};
template <class T> T unbox(const Holder<T> &b) { return b.v; }
int main() {
    Sq q(3);
    printf("%d %d\n", q.area(), q.twice());
    A a;
    B b;
    a.hello();
    b.hello();
    greet(a);
    IntHolder x;
    x.v = 5;
    printf("\n%d\n", unbox(x));
    return 0;
}
