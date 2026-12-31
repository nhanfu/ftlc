struct B { unsigned a : 3; unsigned long b : 31; long c : 5; unsigned d : 32; } s;
int f(void) { return s.a - 2 < 0; }
int g(void) { return -s.a + (s.a << 1) + s.c + s.d; }
int main(void) { return f() + g(); }
