struct p { int x, y; long z; };
int g = 3;
void set(void) { g++; }
int a(struct p *s, int k) { int u = s->x * k + s->y; int v = s->x * k + s->y; s->x = 9; return u + v + s->x + s->y; }
int b(int *q) { int t = *q + g; set(); return t + *q + g; }
long c(struct p *s, int c1) { long r = s->z + 1; if (c1) { r += s->z + 1; s->z = 4; } return r + s->z; }
int d(int *q, int *w) { int t = *q; *w = 7; return t + *q + *w; }
int e(int x, int y) { int r = 0; for (int i = 0; i < 3; i++) { r += (x + y) * (y + x); r += (x < y) + (y > x); } return r + (x + y); }
double f(double x, double y) { return (x / y) + (x / y); }
int main(void) { struct p s = {1, 2, 3}; int q = 5, w = 1;
  int r = a(&s, 4) + b(&q) + (int)c(&s, 1) + d(&q, &q) + d(&q, &w) + e(2, 3) + (int)f(9, 3); return r & 127; }
