struct P { int x; int y; };
int f(struct P p) { return p.x + p.y; }
int main(void) { struct P a = {2, 3}, b = {4, 5}; return f((a, b)); }
