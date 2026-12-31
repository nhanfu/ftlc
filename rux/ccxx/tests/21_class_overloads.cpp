#include <stdio.h>
struct P { int k; };
struct V { int a; };
int g(const V &) { return 1; }
int g(const P &) { return 2; }
int h(V *) { return 3; }
int h(P *) { return 4; }
template <class T> struct Box { T v; };
int w(Box<int> b) { return b.v; }
int w(Box<long> b) { return (int)b.v + 100; }
int main() {
    P p{7};
    V v{1};
    Box<int> bi{5};
    Box<long> bl{6};
    printf("%d%d%d%d %d %d\n", g(p), g(v), h(&v), h(&p), w(bi), w(bl));
    return 0;
}
