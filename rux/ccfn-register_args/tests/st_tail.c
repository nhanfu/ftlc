struct P { long a; long b; };
long g(struct P p, long n) { return p.a + n; }
long k(struct P p) { return g(p, p.b); }
int main(void) { struct P p; p.a = 4; p.b = 5; return (int)k(p); }
