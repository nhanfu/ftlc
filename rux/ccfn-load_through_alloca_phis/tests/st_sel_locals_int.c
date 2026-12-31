int f(int c) {
  int a = 3, b = 9;
  int *p = c ? &a : &b;
  return *p + a;
}
int main(void) { return f(1); }
