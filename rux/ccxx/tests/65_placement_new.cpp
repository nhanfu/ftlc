#include <cstdio>
#include <cstdlib>
#include <new>
struct S {
    int v;
    S(int v) : v(v) {}
    S(const S &o) : v(o.v + 100) {}
    ~S() { printf("d%d ", v); }
};
struct P { int a, b; };
struct V { virtual ~V() { printf("V "); } };
struct W : V { ~W() override { printf("W "); } };
template <class T> void kill(T *p) { p->~T(); }
int main() {
    void *m = malloc(64);
    S *p = new (m) S(5);
    printf("%d ", p->v);
    S q(*p);
    S *r = new (m) S(q);
    printf("%d ", r->v);
    r->~S();
    kill(new (m) S(1));
    int x = 1;
    kill(&x);
    int *ip = new (m) int();
    printf("%d ", *ip);
    ip = new (m) int(7);
    printf("%d ", *ip);
    P one{3, 4};
    P *pp = new (m) P(one);
    P *hp = new P(one);
    printf("%d %d ", pp->a, hp->b);
    pp = new (m) P{8, 9};
    printf("%d %d ", pp->a, pp->b);
    V *v = new (m) W();
    v->~V();
    printf("\n");
    return 0;
}
