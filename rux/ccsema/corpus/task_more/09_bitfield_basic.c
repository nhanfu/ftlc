struct B { unsigned a : 3; unsigned b : 5; };
int main(void) { struct B s; s.a = 5; s.b = 17; return s.a + s.b; }
