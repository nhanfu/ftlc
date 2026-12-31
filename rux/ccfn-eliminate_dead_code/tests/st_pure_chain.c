__attribute__((pure)) int ext_p2(int);
__attribute__((const)) int ext_c2(int, int);
int pc(int a) {
  int a2 = a * 3;
  int r = ext_p2(a2);
  int q = r + ext_c2(a2, a);
  int m = q * 2;
  return a;
}
int main(void) { return pc(4); }
