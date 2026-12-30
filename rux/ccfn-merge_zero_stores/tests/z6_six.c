struct T { long a, b, c, d, e, f; };
void z6(struct T *p, long x) { p->a = 0; p->b = 0; p->c = 0; p->d = 0; p->e = 0; p->f = x; }
int main(void) { struct T t = {1,2,3,4,5,6}; z6(&t, 9); return (int)(t.a + t.f); }
