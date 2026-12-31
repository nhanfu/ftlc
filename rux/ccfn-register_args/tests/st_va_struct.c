struct P { long a; long b; };
long v(int n, ...) { return n; }
long k(struct P p) { return v(1, p) + p.a; }
int main(void) { struct P p; p.a = 4; p.b = 5; return (int)k(p); }
