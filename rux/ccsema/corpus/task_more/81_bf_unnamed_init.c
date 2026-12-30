struct B { unsigned a : 3; unsigned : 4; unsigned b : 5; };
int main(void) { struct B s = {5, 17}; return s.a * 100 + s.b; }
