#include <string.h>
void *keep;
void big_src(char *d, const char *s, long n) {
  for (long i = 0; i < n; i++) d[i] = s[i - 100000000000000000L];
}
void big_dst(char *d, const char *s, long n) {
  for (long i = 0; i < n; i++) d[i + 100000000000000000L] = s[i];
}
int main(void) {
  char buf[64];
  memset(buf, 3, 64);
  memmove(buf + 1, buf, 10);
  big_src(buf + 100000000000000000L, buf, 0);
  big_dst(buf, buf, 0);
  keep = buf;
  return buf[4];
}
