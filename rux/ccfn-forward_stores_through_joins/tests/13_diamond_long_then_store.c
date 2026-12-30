long g;
long f(int c, long *p, long *q) {
  if (c) { *p = 40; } else { *p = 50; *q = 60; }
  return *p + g;
}
int main(void) { long a[2] = {0,0}; return (int)f(0, a, a+1); }
