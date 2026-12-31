struct P { long a; long b; };
long g(struct P p) { return p.a - p.b; }
long k(struct P p) { long *q = &p.b; *q = 7; return g(p) + p.a; }
int main(void) { struct P p; p.a = 4; p.b = 5; return (int)k(p); }
