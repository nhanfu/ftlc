struct S { char a; short b; int c; long d; };
int f(struct S s) { return s.a + s.b + s.c + s.d; }
int main(void) { struct S x = {1, 20, 300, 4000}; return f(x); }
