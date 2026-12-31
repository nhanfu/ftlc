int f(int k) {
  int a = 1, b = 2, c3 = 3;
  int *p;
  switch (k) { case 0: p = &a; break; case 1: p = &b; break; default: p = &c3; break; }
  return *p * 2;
}
int main(void) { return f(1); }
