int count_bits(unsigned long n) {
  int s = 0;
  while (n) {
    s += __builtin_popcountll(n);
    n >>= 1;
  }
  return s;
}
int lowest(unsigned long a, int k) {
  int r = 0;
  for (int i = 0; i < k; i++)
    r += __builtin_ctzll(a + (unsigned long)i) + __builtin_clzll(a ^ (unsigned long)i);
  return r;
}
int main(void) { return count_bits(0xffu) + lowest(12ul, 5); }
