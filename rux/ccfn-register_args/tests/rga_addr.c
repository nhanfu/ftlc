struct P { long a; long b; };
long rd(struct P *p) { return p->a + p->b; }
long byval(struct P p) { return rd(&p) + p.a; }
int main(void) { struct P q; q.a = 1; q.b = 2; return (int)byval(q); }
