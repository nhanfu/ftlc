#include <string.h>
void *keep;
int gn = 24;
void fill_gn(char *p) {
  for (long i = 0; i < gn; i++) p[i] = 5;
}
void fill_int_bound(char *p, int n) {
  for (long i = 0; i < n; i++) p[i] = 6;
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  fill_gn(buf);
  fill_int_bound(buf, 30);
  keep = buf;
  return buf[2];
}
