#include <stdio.h>
struct P { int x, y; };
struct Q { int a; Q(int x, int y) : a(x * 10 + y) {} };
struct V { int n; P d[4]; V() : n(0) {} void push(const P &p) { d[n++] = p; } };
int sum(P p) { return p.x + p.y; }
int sq(const Q &q) { return q.a; }
int two(P a, P b = {7, 8}) { return a.x * 1000 + b.y; }
int main() {
    V v;
    v.push({1, 2});
    v.push({3, 4});
    P p;
    p = {5, 6};
    printf("%d %d %d\n", v.d[0].x + v.d[1].y, sum({p.x, p.y}), sq({1, 2}));
    printf("%d %d\n", two({1, 1}), two(p, {0, 9}));
    for (int i = 0; i < 3; i++) printf("%d ", sum({i, i * 2}));
    printf("\n");
    return 0;
}
