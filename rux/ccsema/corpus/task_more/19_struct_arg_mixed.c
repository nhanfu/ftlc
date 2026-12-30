struct P { int x; int y; };
int f(int a, struct P p, int b) { return a + p.x * 10 + p.y * 100 + b; }
int main(void) { struct P q = {2, 3}; return f(1, q, 4); }
