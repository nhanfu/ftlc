int printf(const char *fmt, ...);
static unsigned char composite[200000];
int main(void) {
  int n = 200000;
  int count = 0;
  for (int rep = 0; rep < 12; rep++) {
    for (int i = 0; i < n; i++) composite[i] = 0;
    count = 0;
    for (int i = 2; i < n; i++) {
      if (composite[i] == 0) {
        count++;
        if (i < 1000) {
          for (int j = i * i; j < n; j += i) composite[j] = 1;
        }
      }
    }
  }
  printf("%d\n", count);
  return 0;
}
