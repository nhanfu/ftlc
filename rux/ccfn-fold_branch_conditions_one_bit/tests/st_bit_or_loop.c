int f(unsigned n) {
  int s = 0;
  for (unsigned i = 0; i < n; i++) {
    if ((i - 0) <= 1 || (i - 2) <= 1) s += 2;
    else s += 1;
  }
  return s;
}
int main(void) { return f(10); }
