#include <string.h>
void *keep;
void fill_calc(char *p, long n, int c) {
  for (long i = 0; i < n; i++) p[i] = (char)(c * 3);
}
void fill_load(char *p, long n, const char *src) {
  char v = *src;
  for (long i = 0; i < n; i++) p[i] = v;
}
int main(void) {
  char buf[64];
  char k = 5;
  memset(buf, 1, 64);
  fill_calc(buf, 30, 4);
  fill_load(buf + 10, 20, &k);
  keep = buf;
  return buf[11];
}
