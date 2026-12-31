#include <string.h>
void *keep;
void rows(char *p, long m, long n) {
  for (long j = 0; j < m; j++) {
    for (long i = 0; i < n; i++) p[i] = 2;
    p += n;
  }
}
int main(void) {
  char buf[128];
  memset(buf, 1, 128);
  rows(buf, 4, 16);
  keep = buf;
  return buf[7];
}
