struct P { int x; int y; };
int f(int a) { struct P p; p.x = a; p.y = a * 2; return p.x + p.y; }
int main(void) { return f(4); }
