struct P { int a; int b; };
struct P mkp(int x) { struct P r; r.a = x; r.b = x + 1; return r; }
int sum(struct P p) { return p.a + p.b; }
int main(void) { return sum(mkp(4)); }
