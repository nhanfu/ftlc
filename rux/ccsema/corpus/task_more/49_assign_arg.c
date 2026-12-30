struct P { int x; int y; };
int f(struct P p) { return p.x + p.y; }
int main(void) { struct P a = {1, 2}, b = {3, 4}; return f(a = b); }
