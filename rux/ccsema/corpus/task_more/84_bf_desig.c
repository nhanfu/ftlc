struct B { unsigned a : 3; unsigned : 2; unsigned b : 4; };
int main(void) { struct B s = {.b = 12, .a = 3}; return s.a * 100 + s.b; }
