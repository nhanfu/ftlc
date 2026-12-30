int f(void) {
  int x = 1;
  long l = 2;
  const int *p = &x;
  int a = _Generic(x, int: 1, default: 0);
  int b = _Generic(l, int: 1, long: 2, default: 0);
  int c = _Generic(p, int *: 1, const int *: 2, default: 0);
  return a + b + c;
}
int main(void) { return f(); }
