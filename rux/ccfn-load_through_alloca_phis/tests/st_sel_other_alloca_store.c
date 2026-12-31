int f(int c) {
  int a = 3, b = 9, z = 0;
  int *p = c ? &a : &b;
  z = 5;
  return *p + z;
}
int main(void) { return f(1); }
