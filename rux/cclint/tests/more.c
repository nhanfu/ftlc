enum color { RED, GREEN, BLUE };
enum five { A, B, C, D, E, F };
struct s { int a[4]; int n; };
int g;

int sw(enum color c, enum five f) {
  int r = 0;
  switch (c) { case RED: r = 1; break; }
  switch (c) { case RED: r = 1; break; case GREEN: break; }
  switch (c) { case RED: case GREEN: case BLUE: break; }
  switch (c) { case RED: break; default: break; }
  switch (f) { case A: break; }
  switch (f) { case A: case B: case C: case D: break; }
  switch (c) { case 7: break; default: break; }
  return r;
}

int sh(int x, long l, unsigned u) {
  int r = 0;
  r += x << 32;
  r += x >> 40;
  r += x << -1;
  r += l << 63;
  r += l << 64;
  r += u << 31;
  r <<= 33;
  return r;
}

int ac(void) {
  int a[3];
  int b[3];
  a[0] = 0;
  b[0] = 0;
  return a == b;
}

int fact(int n) { return n * fact(n - 1); }
int ok(int n) { if (n) return ok(n - 1); return 0; }
void spin(int n) { if (n) spin(n + 1); else spin(n - 1); }
int both(int n) { n = both(n) ? 1 : 2; return n; }
int w(int n) { while (n) w(n); return 0; }

int *p1(void) { int x = 1; return &x; }
int *p2(int y) { return &y; }
int *p3(void) { int arr[4]; arr[0] = 1; return arr; }
int *p4(void) { static int s; return &s; }
int *p5(void) { return &g; }
int *p6(void) { struct s v; v.n = 0; return &v.n; }
int *p7(struct s *q) { return &q->n; }

int sz(int *p, int arr[10], int n) {
  int local[5];
  local[0] = 0;
  return sizeof(p) / sizeof(p[0]) + sizeof(arr) + sizeof local / sizeof local[0] + sizeof(p) + n;
}
