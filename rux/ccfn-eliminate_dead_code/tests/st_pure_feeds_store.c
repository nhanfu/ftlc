__attribute__((pure)) int ext_pf(int);
int gsink;
int pf(int a) {
  int r = ext_pf(a);
  int dead = ext_pf(a + 2) * 4;
  gsink = r;
  return a + dead * 0;
}
int main(void) { return pf(8); }
