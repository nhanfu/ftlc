#include <string.h>
void *keep;
void huge_bound(char *p) {
  for (long i = -100000000000000000L; i < 100000000000000000L; i++) p[i + 5] = 9;
}
void huge_start(char *p, long n) {
  for (long i = 1000000000000000L; i < n; i++) p[i - 1000000000000000L] = 9;
}
int main(void) {
  char buf[64];
  memset(buf, 0, 64);
  huge_bound(buf);
  huge_start(buf, 0);
  keep = buf;
  return buf[0];
}
