#include <string.h>
void *keep;
void shift_copy(char *d, const char *s, long n) {
  for (long i = 0; i < n; i++) d[i + 2] = s[i + 1];
}
void rev_copy(char *d, const char *s, long n) {
  for (long i = 0; i < n; i++) d[i] = s[i + 3];
}
int main(void) {
  char buf[64];
  memset(buf, 3, 64);
  memmove(buf + 1, buf, 10);
  shift_copy(buf, buf + 8, 20);
  rev_copy(buf + 4, buf, 10);
  keep = buf;
  return buf[4];
}
