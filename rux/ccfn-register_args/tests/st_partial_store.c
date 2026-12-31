struct P { long a; long b; };
long k(struct P p) { return p.a + p.b; }
int main(void) { struct P p; p.a = 4; p.b = 5; ((int *)&p)[1] = 9; return (int)k(p); }
