#include <stdio.h>
namespace {
int hidden = 3;
template <class T> T id(T v) { return v; }
}
namespace a::b {
int v = 4;
namespace c { int w = 5; }
}
struct B {
    int v = 1;
    virtual void show() { printf("B%d ", v); }
    static int f() { return 7; }
};
struct D : B {
    void show() override {
        B::show();
        printf("D%d ", B::f());
    }
    void set() {
        B::v = 3;
        D::show();
    }
};
template <class T> struct Stack {
    T d[8];
    int n = 0;
    void push(const T &x) { d[n++] = x; }
    T pop() { return d[--n]; }
    bool empty() const { return n == 0; }
};
void first(int *const &p) { printf("%d", *p); }
void reset(int *&p) { p = nullptr; }
int main() {
    printf("%d %d %d\n", id(hidden), a::b::v, a::b::c::w);
    D d;
    B *p = &d;
    p->show();
    d.set();
    Stack<const char *> s;
    s.push("a");
    s.push("b");
    while (!s.empty()) printf("%s", s.pop());
    int x = 5;
    first(&x);
    int arr[2] = {7, 8};
    first(arr);
    int *q = &x;
    reset(q);
    printf(" %d\n", q == nullptr);
    return 0;
}
