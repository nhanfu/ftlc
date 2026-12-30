struct B { unsigned a : 20; unsigned b : 20; unsigned c : 4; };
int main(void) { struct B s; s.a = 100000; s.b = 500000; s.c = 15; return s.a + s.b + s.c; }
