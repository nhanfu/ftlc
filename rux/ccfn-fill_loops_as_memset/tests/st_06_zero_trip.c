#include <string.h>
void *keep;
void zf(char *p, long n) {
  for (long i = 0; i < n; i++) p[i] = 2;
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  zf(buf, 0);
  zf(buf, 3);
  zf(buf, 12);
  keep = buf;
  return buf[1];
}
