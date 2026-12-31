struct S { int a; int b; long c; };
static struct S s;
static const struct S t = {1, 2, 3};
int f(void) { return s.a + s.b + (int)s.c + t.b; }
int main(void) { return f(); }
