unsigned long halving_select(unsigned long *a, unsigned long n, unsigned long key) {
  unsigned long base = 0, c = 0;
  unsigned int step = (unsigned int)n;
  while ((c = a[base + step] < key, base = c ? 8L : 0L, step > 1)) {
    step = step >> 1;
  }
  return base;
}
int main(void) {
  unsigned long a[16];
  for (unsigned long i = 0; i < 16; i++) a[i] = i * 3;
  return (int)halving_select(a, 16, 20);
}
