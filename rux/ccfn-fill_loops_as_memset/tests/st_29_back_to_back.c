#include <string.h>
void *keep;
void two_fills(char *p, long n, long m) {
  for (long i = 0; i < n; i++) p[i] = 1;
  for (long j = 0; j < m; j++) p[j + n] = 2;
}
int main(void) {
  char buf[64];
  memset(buf, 0, 64);
  two_fills(buf, 20, 30);
  keep = buf;
  return buf[21];
}
