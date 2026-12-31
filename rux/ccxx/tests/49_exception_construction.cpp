#include <stdio.h>
struct S {
    int v;
    S(int v) : v(v) { if (v < 0) throw v; }
    ~S() { printf("~S%d ", v); }
};
struct P { int v; };
P make(int v) { if (v < 0) throw v; return {v}; }
P pass(int v) { P t = make(v); return t; }
struct B { virtual void f(int x) { if (x) throw x; printf("b "); } };
int main() {
    try { S a(1); S s(-1); printf("no"); } catch (int e) { printf("c%d ", e); }
    try { P s = pass(-2); printf("no%d", s.v); } catch (int e) { printf("c%d ", e); }
    try { S *s = new S(-3); printf("no%d", s->v); } catch (int e) { printf("c%d ", e); }
    B b;
    B *p = &b;
    try { p->f(0); p->f(4); printf("no"); } catch (int e) { printf("c%d\n", e); }
    P ok = pass(5);
    printf("%d\n", ok.v);
    return 0;
}
