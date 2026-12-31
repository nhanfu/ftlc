unsigned long halving_offset(unsigned long *a, unsigned long n, unsigned long key) {
  unsigned long base = 0, c = 0;
  unsigned int step = (unsigned int)n;
  while ((c = a[base + step + 2] < key, base = c ? 5L : 3L, step > 1)) {
    step = step >> 1;
  }
  return base;
}
int main(void) {
  unsigned long a[32];
  for (unsigned long i = 0; i < 32; i++) a[i] = i * 3;
  return (int)halving_offset(a, 16, 20);
}
