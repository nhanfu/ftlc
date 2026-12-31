int f(int c) {
  int a = 3, b = 9;
  int *p;
  if (c) p = &a; else p = &b;
  return *p + 1;
}
int main(void) { return f(0); }
