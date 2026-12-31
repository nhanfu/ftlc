struct P { int a; int b; };
struct P mkp(int x) { struct P r; r.a = x; r.b = x + 1; return r; }
int main(void) { mkp(3); return 0; }
