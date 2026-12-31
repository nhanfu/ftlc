struct P { long a; long b; };
long many(long a, long b, long c, long d, long e, long f, struct P p, struct P q) { return a + b + c + d + e + f + p.a + q.b; }
int main(void) { struct P p; struct P q; p.a = 1; p.b = 2; q.a = 3; q.b = 4; return (int)many(1, 2, 3, 4, 5, 6, p, q); }
