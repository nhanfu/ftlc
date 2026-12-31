struct S6 { short a, b, c, d, e, f; };
int k(struct S6 x) { return x.a + x.f; }
int main(void) { struct S6 x; x.a = 1; x.b = 2; x.c = 3; x.d = 4; x.e = 5; x.f = 6; return k(x); }
