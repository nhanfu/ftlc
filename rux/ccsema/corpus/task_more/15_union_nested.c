struct S { int t; union { int i; short s; } u; };
int main(void) { struct S x; x.t = 2; x.u.s = 300; return x.t + x.u.i; }
