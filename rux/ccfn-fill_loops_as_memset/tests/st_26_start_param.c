#include <string.h>
void *keep;
void from(char *p, long s, long n) {
  for (long i = s; i < n; i++) p[i] = 4;
}
void from_unsigned(char *p, unsigned long s, unsigned long n) {
  for (unsigned long i = s; i < n; i++) p[i] = 4;
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  from(buf, 5, 40);
  from_unsigned(buf, 2, 50);
  keep = buf;
  return buf[6];
}
