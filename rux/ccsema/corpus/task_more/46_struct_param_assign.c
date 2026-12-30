struct P { int x; int y; };
int f(struct P p) { struct P q = p; p.x += 5; return p.x + q.x; }
int main(void) { struct P a = {2, 3}; return f(a); }
