void ext_v(int);
__attribute__((pure)) void ext_pv(int);
int vi(int a) {
  int t = a * 6;
  ext_v(t);
  ext_pv(a);
  return 1;
}
int main(void) { return vi(2); }
