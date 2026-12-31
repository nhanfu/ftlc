struct B { long a, b, c, d; };
long k(struct B x) { return x.a + x.d; }
int main(void) { struct B x; x.a = 1; x.b = 2; x.c = 3; x.d = 4; return (int)k(x); }
