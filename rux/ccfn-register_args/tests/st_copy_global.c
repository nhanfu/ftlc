struct P { long a; long b; };
struct P gp = { 3, 4 };
void touch(void);
long k(struct P p) { return p.a * p.b; }
void touch(void) { gp.a = 10; }
int main(void) { struct P p = gp; touch(); return (int)k(p) + (int)k(gp); }
