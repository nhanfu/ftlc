struct Q { int a; float f; };
struct Q mkq(int x) { struct Q q; q.a = x; q.f = 1.5f; return q; }
int useq(struct Q q) { return q.a + (int)q.f; }
int main(void) { struct Q z = mkq(7); return useq(z); }
