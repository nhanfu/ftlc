struct S { long a, b, c, d; };
void z1(struct S *p) { p->a = 0; p->b = 0; p->c = 0; p->d = 0; }
int main(void) { struct S s = {1, 2, 3, 4}; z1(&s); return (int)(s.a + s.d); }
