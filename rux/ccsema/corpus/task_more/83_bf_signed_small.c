struct B { signed char a : 3; short b : 5; int c : 4; };
int main(void) { struct B s; s.a = -3; s.b = -9; s.c = -8; return s.a * 100 + s.b * 10 + s.c; }
