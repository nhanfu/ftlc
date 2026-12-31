#include <string.h>
void *keep;
int fill(char *p, long n, int flag) {
  int r = flag;
  for (long i = 0; i < n; i++) p[i] = 0x33;
  if (flag) r = 2;
  return r;
}
int main(void) {
  char buf[64];
  memset(buf, 6, 64);
  int a = fill(buf, 12, 1);
  int b = fill(buf + 8, 3, 0);
  keep = buf;
  return a + b + buf[10];
}
