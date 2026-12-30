int ext_side(int);
int p(int a) {
  int r = ext_side(a);
  int w = a + 1;
  return a * 2;
}
int main(void) { return p(5); }
