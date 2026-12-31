struct C5 { char a; char b; char c; char d; char e; };
int k(struct C5 x) { return x.a + x.b + x.c + x.d + x.e; }
int main(void) { struct C5 x; x.a = 1; x.b = 2; x.c = 3; x.d = 4; x.e = 5; return k(x); }
