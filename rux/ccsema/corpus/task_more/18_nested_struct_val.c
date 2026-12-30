struct P { int x; int y; };
struct O { struct P a; int z; };
struct O f(struct O o) { o.a.x += 1; return o; }
int main(void) { struct O q; q.a.x = 4; q.a.y = 5; q.z = 6; return f(q).a.x + f(q).z; }
