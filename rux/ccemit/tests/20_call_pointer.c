long accumulate(int *p, int n, long start) {
  long s = start;
  for (int i = 0; i < n; i++) {
    p[i] = p[i] * 2 + 1;
    s += p[i];
  }
  return s;
}
int main(void) {
  int a[6];
  for (int i = 0; i < 6; i++) a[i] = i - 2;
  long r = accumulate(a, 6, 100L);
  return (int)(r & 255);
}
