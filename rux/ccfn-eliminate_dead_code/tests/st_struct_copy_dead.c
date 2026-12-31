struct big { int a[6]; };
int sc(int n) {
  struct big s1;
  struct big s2;
  s2.a[0] = n;
  s2.a[1] = n + 1;
  s1 = s2;
  return n * 2;
}
int main(void) { return sc(4); }
