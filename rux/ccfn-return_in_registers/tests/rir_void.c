struct P { long a; long b; };
void fill(struct P *out, long x) { out->a = x; out->b = x * 2; }
struct P id(struct P p) { return p; }
int main(void) { struct P p; fill(&p, 3); p = id(p); return (int)p.b; }
