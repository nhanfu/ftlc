struct P { int x; int y; };
struct P flip(struct P p) { int t = p.x; p.x = p.y; p.y = t; return p; }
int main(void) { struct P a = {3, 8}; return flip(flip(a)).x; }
