struct B { char a; short b; int c; };
struct B mkb(int x) { struct B r; r.a = (char)x; r.b = (short)(x * 2); r.c = x * 3; return r; }
int main(void) { struct B v = mkb(5); return v.a + v.b + v.c; }
