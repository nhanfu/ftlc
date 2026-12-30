struct B { unsigned a : 4; unsigned b : 4; };
int main(void) { struct B s; s.a = 7; s.a += 3; s.a++; return s.a + s.b++; }
