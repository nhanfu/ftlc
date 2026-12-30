struct P { int x; int y; };
struct P make(int x) { struct P p; p.x = x; p.y = x + 1; return p; }
int f(struct P p, int k) { return p.x + p.y + k; }
int main(void) { return f(make(3), 4); }
