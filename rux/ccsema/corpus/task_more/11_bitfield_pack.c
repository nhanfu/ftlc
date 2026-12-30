struct B { unsigned a : 4; unsigned b : 12; unsigned c : 16; };
int main(void) { struct B s; s.a = 9; s.b = 300; s.c = 4000; return s.a + s.b + s.c; }
