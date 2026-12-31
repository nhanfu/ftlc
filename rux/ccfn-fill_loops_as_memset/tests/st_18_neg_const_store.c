#include <string.h>
void *keep;
void fill_neg(char *p, long n) {
  for (long i = 0; i < n; i++) p[i] = -1;
}
void fill_big(char *p, long n) {
  for (long i = 0; i < n; i++) p[i] = 0xffff;
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  fill_neg(buf, 20);
  fill_big(buf + 20, 12);
  keep = buf;
  return buf[1];
}
