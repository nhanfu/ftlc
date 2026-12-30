struct B { unsigned a : 3; int b : 5; unsigned c : 8; };
int main(void) { struct B s = {5, -3, 200}; return s.a + s.b + s.c; }
