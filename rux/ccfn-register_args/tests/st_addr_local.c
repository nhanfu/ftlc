struct P { long a; long b; };
long k(struct P p) { long *q = &p.a; *q = *q + 1; return p.a + p.b; }
int main(void) { struct P p; p.a = 4; p.b = 5; return (int)k(p); }
