int g(int c, int a, int b);
__attribute__((noinline)) int f(int c) {
  int x = 1, y = 2;
  int *p = c ? &x : &y;
  return *p;
}
__attribute__((noinline)) int h(int c, int a) {
  int x = a, y = a + 3;
  int *p;
  if (c) p = &x; else p = &y;
  return *p + 1;
}
__attribute__((noinline)) int k(int c, int a) {
  int x = a, y = a + 3;
  int *p = c ? &x : &y;
  *p = 7;
  return x + y;
}
int main(int argc, char **argv) { return f(argc) + h(argc, argc) + k(argc, argc) + (argv != 0); }
