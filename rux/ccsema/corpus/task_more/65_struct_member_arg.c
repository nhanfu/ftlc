struct P { int x; int y; };
struct O { struct P in; int z; };
int f(struct P p) { return p.x * 10 + p.y; }
int main(void) { struct O o; o.in.x = 4; o.in.y = 5; o.z = 6; return f(o.in) + f(o.in); }
