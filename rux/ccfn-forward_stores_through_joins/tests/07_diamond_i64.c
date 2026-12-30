int g;
long f(int c, long *p) {
  if (c) *p = 11; else *p = 22;
  return *p + g;
}
int main(void) { long x = 0; return (int)f(0, &x); }
