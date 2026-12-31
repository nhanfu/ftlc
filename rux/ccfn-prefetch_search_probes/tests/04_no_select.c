unsigned long no_select(unsigned long *a, unsigned long n, unsigned long key) {
  unsigned long base = 0;
  unsigned int step = (unsigned int)n;
  while (step > 1) {
    step = step >> 1;
    if (a[base + step] < key) base = base + step;
  }
  return base;
}
int main(void) {
  unsigned long a[16];
  for (unsigned long i = 0; i < 16; i++) a[i] = i * 3;
  return (int)no_select(a, 16, 20);
}
