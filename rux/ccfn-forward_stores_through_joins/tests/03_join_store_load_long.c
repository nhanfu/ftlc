long g2;
long f(int c, long *p, long *q) {
  if (c > 3) { p[0] = 5; q[0] = 6; } else { p[0] = 7; }
  long r = p[0];
  long s = q[0];
  return r + s + g2;
}
int main(void) { long a[2] = {1, 2}; return (int)f(2, a, a + 1); }
