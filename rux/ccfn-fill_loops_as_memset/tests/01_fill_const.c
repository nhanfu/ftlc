#include <string.h>
void *keep;
void fill(char *p, long n) {
  for (long i = 0; i < n; i++) p[i] = 0x5a;
}
void zero(char *p, long n) {
  for (long i = 0; i < n; i++) p[i] = 0;
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  fill(buf, 40);
  zero(buf, 20);
  keep = buf;
  return buf[3];
}
