struct P { long a; long b; };
long g(struct P p) { return p.a * p.b; }
long k(struct P p) { struct P t = p; t.a = t.a + 1; return g(t) + g(p); }
int main(void) { struct P p; p.a = 4; p.b = 5; return (int)k(p); }
