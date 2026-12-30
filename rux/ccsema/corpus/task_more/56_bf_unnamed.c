struct B { unsigned a : 3; unsigned : 2; unsigned b : 4; };
int main(void) { struct B s; s.a = 5; s.b = 9; return s.a * 10 + s.b; }
