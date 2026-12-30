int printf(const char *fmt, ...);
int main(void) {
  int s = 0;
  int x = 12345;
  for (int r = 0; r < 2000; r++) {
    for (int i = 1; i <= 2000; i++) {
      x = (x * 1103515245 + 12345) & 0x7fffffff;
      if ((i & 3) == 0) {
        s = s + (x >> 8) - i;
      } else if ((i & 3) == 1) {
        s = s ^ (x & 255);
      } else {
        s = s + (i * i);
      }
      if (s > 100000000) {
        s = s - 77777777;
      }
    }
  }
  printf("%d\n", s);
  return 0;
}
