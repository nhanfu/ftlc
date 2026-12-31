int f(int c, int x) {
  int a = 3, b = 9;
  if (x) { a = 5; b = 6; }
  int *p = c ? &a : &b;
  return *p;
}
int main(void) { return f(1, 1); }
