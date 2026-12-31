struct T { long a; long b; long c; };
long tot(struct T t) { return t.a + t.b + t.c; }
int main(void) { struct T t; t.a = 1; t.b = 2; t.c = 3; return (int)tot(t); }
