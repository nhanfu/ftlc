struct P { long a; long b; };
long sum(struct P p) { return p.a + p.b; }
long build(long x, long y) { struct P q; q.a = x; q.b = y; return sum(q); }
int main(void) { return (int)build(3, 4); }
