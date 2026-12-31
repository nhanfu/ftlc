struct P { long a; long b; };
long ext(long x);
long k(struct P p) { long t = ext(p.a); return t + p.b; }
long ext(long x) { return x * 2; }
int main(void) { struct P p; p.a = 4; p.b = 5; return (int)k(p); }
