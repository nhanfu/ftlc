struct C { char a; char b; char c; };
struct C mkc(int x) { struct C r; r.a = (char)x; r.b = (char)(x + 1); r.c = 3; return r; }
int main(void) { struct C v = mkc(7); return v.a + v.b + v.c; }
