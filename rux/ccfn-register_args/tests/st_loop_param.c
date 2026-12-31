struct P { long a; long b; };
long k(struct P p) { long s = 0; for (long i = 0; i < p.b; ++i) s += p.a + i; return s; }
int main(void) { struct P p; p.a = 1; p.b = 6; return (int)k(p); }
