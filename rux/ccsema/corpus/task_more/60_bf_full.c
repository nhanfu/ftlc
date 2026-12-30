struct B { int a : 32; unsigned b : 32; };
int main(void) { struct B s; s.a = -5; s.b = 4000000000u; return s.a + (s.b > 1); }
