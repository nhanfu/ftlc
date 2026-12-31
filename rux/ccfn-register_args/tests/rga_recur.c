struct P { long a; long b; };
long rec(struct P p, long n) { if (n == 0) return p.a; p.a = p.a + p.b; return rec(p, n - 1); }
int main(void) { struct P p; p.a = 1; p.b = 2; return (int)rec(p, 3); }
