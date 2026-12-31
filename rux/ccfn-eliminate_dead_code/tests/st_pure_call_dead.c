__attribute__((pure)) int ext_pure(int);
__attribute__((const)) int ext_const(int);
__attribute__((pure)) void ext_pure_v(int);
int f(int a) {
  int r = ext_pure(a);
  int s = ext_const(a + 1);
  ext_pure_v(a);
  return a * 2;
}
int main(void) { return f(5); }
