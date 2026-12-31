__attribute__((const)) int ext_cl(int);
int pl(int n) {
  int acc = 0;
  int last = 0;
  for (int i = 0; i < n; ++i) {
    acc = acc + i;
    last = ext_cl(i);
  }
  return acc;
}
int main(void) { return pl(5); }
