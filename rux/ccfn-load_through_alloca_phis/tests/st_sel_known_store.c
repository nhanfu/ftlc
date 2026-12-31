int f(int c) {
  int a = 3, b = 9;
  a = 11;
  b = 12;
  int *p = c ? &a : &b;
  return *p;
}
int main(void) { return f(0); }
