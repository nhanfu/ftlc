int f(int a) {
  int r;
  switch (a) {
  case 1: r = 5; break;
  case 2: r = 9; break;
  default: r = a;
  }
  return r;
}
int main(void) { return f(2); }
