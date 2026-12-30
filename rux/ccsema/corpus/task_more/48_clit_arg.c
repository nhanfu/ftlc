struct P { int x; int y; };
int f(struct P p) { return p.x * 10 + p.y; }
int main(void) { return f((struct P){4, 5}); }
