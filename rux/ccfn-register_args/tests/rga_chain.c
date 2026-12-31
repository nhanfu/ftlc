struct P { long a; long b; };
struct P step(struct P p) { struct P r; r.a = p.a + 1; r.b = p.b * 2; return r; }
long run(long x) { struct P p; p.a = x; p.b = x + 1; struct P q = step(p); return step(q).a + q.b; }
int main(void) { return (int)run(5); }
