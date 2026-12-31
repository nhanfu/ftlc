#include <stdio.h>
struct Node { int v; int get() const { return v; } };
class Ptr {
    Node *p;
public:
    Ptr(Node *q) : p(q) {}
    Node &operator*() const { return *p; }
    Node *operator->() const { return p; }
    bool operator!() const { return p == nullptr; }
};
struct It {
    int i;
    int operator*() const { return i * 2; }
    It &operator++() { ++i; return *this; }
    bool operator!=(const It &o) const { return i != o.i; }
};
struct Range {
    int n;
    It begin() const { return It{0}; }
    It end() const { return It{n}; }
};
struct V { int a; };
V operator*(const V &x) { return V{x.a + 100}; }
V operator*(const V &x, const V &y) { return V{x.a * y.a}; }
int main() {
    Node n{5};
    Ptr p(&n);
    (*p).v++;
    p->v += 2;
    printf("%d %d %d %d\n", (*p).v, p->get(), p->v, !p);
    for (int x : Range{4}) printf("%d ", x);
    V a{3}, b{4};
    printf("| %d %d\n", (*a).a, (a * b).a);
    return 0;
}
