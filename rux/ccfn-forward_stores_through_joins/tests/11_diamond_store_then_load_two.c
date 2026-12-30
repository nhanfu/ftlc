int g;
int f(int c, int *p) {
  if (c > 2) *p = 7; else *p = 9;
  int a = *p;
  int b = *p + 1;
  return a * b + g;
}
int main(void) { int x = 0; return f(3, &x); }
