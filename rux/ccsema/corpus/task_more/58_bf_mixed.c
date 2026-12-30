struct B { unsigned char a : 3; unsigned short b : 9; int c : 5; };
int main(void) { struct B s; s.a = 6; s.b = 300; s.c = -7; return s.a + s.b + s.c; }
