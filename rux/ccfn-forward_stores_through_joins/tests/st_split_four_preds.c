int g;
int f(int a, int b, long *p) {
  if (a) { if (b) *p = 5; else *p = 6; }
  else { if (b) *p = -7; else { g++; *p = 8; } }
  return (int)*p + g;
}
int main(void) { long x = 0; return f(0, 0, &x); }
