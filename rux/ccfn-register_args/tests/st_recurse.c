struct P { long a; long n; };
long r(struct P p) { if (p.n == 0) return p.a; p.n = p.n - 1; p.a = p.a + 2; return r(p); }
int main(void) { struct P p; p.a = 1; p.n = 4; return (int)r(p); }
