struct P { int x; int y; };
struct P make(int x, int y) { struct P p; p.x = x; p.y = y; return p; }
int main(void) { return make(1, 2).y; }
