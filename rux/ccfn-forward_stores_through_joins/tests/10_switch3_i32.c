int g;
int f(int k, int *p) {
  switch (k) {
  case 0: *p = 100; break;
  case 1: *p = 200; break;
  case 2: *p = 300; break;
  default: *p = 400; break;
  }
  return *p + g;
}
int main(void) { int x = 0; return f(2, &x); }
