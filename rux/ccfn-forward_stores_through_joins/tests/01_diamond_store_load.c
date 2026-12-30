int g;
int f(int c, int *p) {
  if (c) *p = 1; else *p = 2;
  return *p + g;
}
int main(void) { int x = 0; return f(1, &x); }
