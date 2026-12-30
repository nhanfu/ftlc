union U { int i; struct { signed int a : 4; unsigned b : 4; } s; };
int main(void) { union U u; u.i = 0; u.s.a = -3; u.s.b = 9; return u.s.a * 100 + u.s.b + u.i; }
