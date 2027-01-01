#include <cstdio>
#include <initializer_list>
struct Node {
    int v;
    Node *l = nullptr, *r = nullptr;
};
void ins(Node *&root, int v) {
    if (!root) {
        root = new Node{v};
        return;
    }
    ins(v < root->v ? root->l : root->r, v);
}
void walk(const Node *n) {
    if (!n)
        return;
    walk(n->l);
    printf("%d", n->v);
    walk(n->r);
}
template <class T> struct Box {
    using value_type = T;
    T v;
};
template <class B> typename B::value_type get(const B &b) { return b.v; }
struct A {
    using value_type = int;
    typedef double other;
    value_type v;
    other w;
};
struct P {
    int a;
};
int main() {
    Node *root = nullptr;
    for (int v : {5, 3, 8, 1, 4})
        ins(root, v);
    walk(root);
    printf("\n");
    Box<int> b{4};
    Box<int>::value_type x = get(b);
    A a{4, 2.5};
    A::value_type y = a.v;
    A::other z = a.w;
    printf("%d %d %.1f\n", x, y, z);
    for (auto d : {1.5, 2.0})
        printf("%.1f ", d);
    for (const char *s : {"a", "b"})
        printf("%s", s);
    for (P p : {P{1}, P{2}}) {
        printf("%d", p.a);
    }
    int k = 2;
    for (const auto &q : {4, 6})
        printf("%d", q + k);
    int m = 1, n = 2;
    (k > 0 ? m : n) = 7;
    printf(" %d%d\n", m, n);
    return 0;
}
