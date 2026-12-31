int calc(int a) {
  int x = a + 1;
  int y = x * 2;
  int unused = a - 7;
  return y + x;
}
int keep(int a) {
  int x = a;
  int *p = &x;
  return *p + x;
}
int main(void) { return calc(5) + keep(3); }
