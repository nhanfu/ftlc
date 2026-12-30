struct P { int x; int y; };
int f(struct P p) { return p.x * 10 + p.y; }
int main(void) { struct P q = {3, 4}; return f(q); }
