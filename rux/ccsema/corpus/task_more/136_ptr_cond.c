int f(int *p, const int *q, int c) {
  void *v = c ? p : (void *)0;
  const void *w = c ? p : q;
  const int *r = c ? p : q;
  if (v != 0 && w != 0) {
    return *r;
  }
  return 0;
}
int main(void) { int x = 1; return f(&x, &x, 1); }
