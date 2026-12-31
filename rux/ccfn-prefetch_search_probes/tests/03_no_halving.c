unsigned long no_halving(unsigned long *a, unsigned long n, unsigned long key) {
  unsigned long base = 0, c = 0, i = 0;
  while ((c = a[base + i] < key, base = c ? 8L : 0L, i < n)) {
    i = i + 1;
  }
  return base;
}
int main(void) {
  unsigned long a[16];
  for (unsigned long i = 0; i < 16; i++) a[i] = i * 3;
  return (int)no_halving(a, 16, 20);
}
