struct P { int x; int y; };
struct Q { struct P p; int z; };
int main(void) { struct Q q = {{1, 2}, 3}; return q.p.x + q.p.y + q.z; }
