struct P { char c[12]; int x; };
int f(const struct P *p) { return p->x + p->c[0]; }
int main(void) { struct P p = { { 1 }, 7 }; return f(&p); }
