struct S { unsigned char a, b; };
void f(struct S *p) { p->a = 1; p->b = 2; }
int main(void) { struct S s; f(&s); return s.a + s.b; }
