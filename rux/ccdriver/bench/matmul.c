int printf(const char *fmt, ...);
static int a[80 * 80];
static int b[80 * 80];
static int c[80 * 80];
int main(void) {
  int n = 80;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      a[i * n + j] = (i * 31 + j * 17) & 255;
      b[i * n + j] = (i * 13 + j * 7 + 1) & 255;
      c[i * n + j] = 0;
    }
  }
  for (int rep = 0; rep < 16; rep++) {
    for (int i = 0; i < n; i++) {
      for (int k = 0; k < n; k++) {
        int av = a[i * n + k];
        for (int j = 0; j < n; j++) {
          c[i * n + j] += av * b[k * n + j];
        }
      }
    }
  }
  int s = 0;
  for (int i = 0; i < n * n; i++) s = s + (c[i] & 255);
  printf("%d\n", s & 0x7fffffff);
  return 0;
}
