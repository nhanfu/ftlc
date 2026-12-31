#include <string.h>
void *keep;
void cp(char *d, const char *s, long n) {
  for (long i = 0; i < n; i++) d[i] = s[i];
}
int main(void) {
  char buf[64];
  memset(buf, 3, 64);
  memmove(buf + 1, buf, 10);
  cp(buf, buf + 30, 12);
  keep = buf;
  return buf[4];
}
