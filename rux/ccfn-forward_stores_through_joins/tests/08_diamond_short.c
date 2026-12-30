int g;
int f(int c, short *p) {
  if (c) *p = 3; else *p = -4;
  return *p + g;
}
int main(void) { short x = 0; return f(1, &x); }
