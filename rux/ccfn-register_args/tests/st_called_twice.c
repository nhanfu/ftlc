struct P { long a; long b; };
long k(struct P p) { return p.a + p.b; }
int main(void) { struct P p; p.a = 4; p.b = 5; return (int)k(p) + (int)k(p); }
