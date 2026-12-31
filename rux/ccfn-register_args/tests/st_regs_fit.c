struct P { long a; long b; };
long f(long a, long b, long c, long d, struct P p) { return a + b + c + d + p.a + p.b; }
int main(void) { struct P p; p.a = 1; p.b = 2; return (int)f(1, 2, 3, 4, p); }
