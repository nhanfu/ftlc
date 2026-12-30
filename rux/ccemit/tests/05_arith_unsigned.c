int main(void) {
  unsigned int u = 4000000000u;
  unsigned int q = u / 7u;
  unsigned int r = u % 7u;
  unsigned long v = 18000000000000000000ULL;
  unsigned long ql = v / 1000000007UL;
  unsigned long rl = v % 1000000007UL;
  return (int)((q + r + ql + rl) & 255u);
}
