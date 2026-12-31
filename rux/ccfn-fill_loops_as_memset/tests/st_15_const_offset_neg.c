#include <string.h>
void *keep;
void neg(char *p, long n) {
  for (long i = 0; i < n; i++) p[i - 2] = 5;
}
void big(char *p, long n) {
  for (long i = 0; i < n; i++) p[i * 1] = 5;
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  neg(buf + 4, 20);
  big(buf, 16);
  keep = buf;
  return buf[3];
}
