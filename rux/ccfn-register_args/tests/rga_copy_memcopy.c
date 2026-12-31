struct P { long a; long b; };
struct P mk(long x) { struct P p; p.a = x; p.b = x + 1; return p; }
long sum(struct P p) { return p.a + p.b; }
long use(long x) { struct P q = mk(x); return sum(q) + q.a; }
int main(void) { return (int)use(3); }
