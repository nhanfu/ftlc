struct P { long a; long b; };
void sink(struct P *q);
long k(struct P p) { sink(&p); return p.a; }
void sink(struct P *q) { q->b = 9; }
int main(void) { struct P p; p.a = 4; p.b = 5; return (int)k(p); }
