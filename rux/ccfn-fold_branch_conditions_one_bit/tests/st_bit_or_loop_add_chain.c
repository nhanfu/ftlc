int f(unsigned n, int a) {
  int s = 0;
  for (unsigned i = 0; i < n; i++) {
    unsigned m = i + 0u;
    if (((m + 0u) <= 0) || ((m + 4294967295u) <= 0) || ((i & 7) <= 1)) ; else s -= a;
  }
  return s;
}
int main(void) { return f(12, 3) + f(5, 1); }
