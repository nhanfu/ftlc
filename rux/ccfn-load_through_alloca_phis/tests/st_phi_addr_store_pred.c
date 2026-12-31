int f(int c, int v) {
  int a = 3, b = 9;
  int *p;
  if (c) { a = v; p = &a; } else { p = &b; }
  return *p;
}
int main(void) { return f(1, 8); }
