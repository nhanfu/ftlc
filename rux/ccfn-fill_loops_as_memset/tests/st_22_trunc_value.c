#include <string.h>
void *keep;
void fill_wide(char *p, long n, long v) {
  for (long i = 0; i < n; i++) p[i] = (char)v;
}
void fill_short_val(char *p, long n, short v) {
  for (long i = 0; i < n; i++) p[i] = v;
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  fill_wide(buf, 30, 0x1234);
  fill_short_val(buf, 16, 0x77);
  keep = buf;
  return buf[3];
}
