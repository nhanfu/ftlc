struct P { int x; int y; };
struct P make(int x) { struct P p; p.x = x; p.y = x + 2; return p; }
int main(void) { struct P q; q = make(4); return q.y; }
