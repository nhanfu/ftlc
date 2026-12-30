struct P { int x; int y; };
struct Q { struct P p; int z; };
int main(void) { struct Q q = {.p.y = 4, .z = 2}; return q.p.x + q.p.y + q.z; }
