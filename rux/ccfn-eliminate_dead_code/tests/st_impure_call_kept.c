int ext_side(int);
__attribute__((pure)) int ext_pure(int);
int f(int a) {
  int r = ext_side(a) + 1;
  int s = ext_pure(a) + 2;
  return ext_pure(a) + a;
}
int main(void) { return f(3); }
