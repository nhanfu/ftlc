struct P { int x; int y; };
static struct P make_p(int x, int y) { struct P p; p.x = x; p.y = y; return p; }
static int sum_p(struct P p) { return p.x * 3 + p.y * 5; }
int main(void) { struct P p = make_p(4, 7); return sum_p(p); }
