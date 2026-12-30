struct B { unsigned a : 4; unsigned b : 8; int c : 6; };
struct B f(struct B s) { s.a += 1; s.b += 2; s.c -= 3; return s; }
int main(void) { struct B x; x.a = 3; x.b = 20; x.c = -5; return f(x).a + f(x).b; }
