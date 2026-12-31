#include <string.h>
void *keep;
void fillv(char *p, long n, int c) {
  for (long i = 0; i < n; i++) p[i] = (char)c;
}
void fill_off(char *p, long n) {
  for (long i = 0; i < n; i++) p[i + 3] = 7;
}
int main(void) {
  char buf[64];
  memset(buf, 2, 64);
  fillv(buf, 30, 9);
  fill_off(buf, 20);
  keep = buf;
  return buf[5];
}
