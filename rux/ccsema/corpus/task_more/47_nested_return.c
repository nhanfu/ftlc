struct P { int x; int y; };
struct P make(int x) { struct P p; p.x = x; p.y = x + 1; return p; }
struct P pass(struct P p) { p.x += 10; return p; }
int main(void) { return pass(make(3)).x; }
