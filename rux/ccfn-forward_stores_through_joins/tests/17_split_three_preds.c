int g;
int f(int a, int b, long *p) {
  if (a) { if (b) *p = 5; else *p = 6; }
  else { *p = 7; }
  return (int)*p + g;
}
int main(void) { long x = 0; return f(1, 0, &x); }
