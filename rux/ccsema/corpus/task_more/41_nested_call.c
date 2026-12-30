struct P { int x; int y; };
struct P make(int x) { struct P p; p.x = x; p.y = x + 1; return p; }
int id(struct P p) { return p.y; }
int main(void) { return id(make(3)); }
