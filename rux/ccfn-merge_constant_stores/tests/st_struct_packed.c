struct sp { char a; char b; short c; int d; long e; };
struct sp mk(void) { struct sp x; x.a = 1; x.b = 2; x.c = 3; x.d = 4; x.e = 5; return x; }
int main(void) { struct sp x = mk(); return x.a + x.b + x.c + x.d + (int)x.e; }
