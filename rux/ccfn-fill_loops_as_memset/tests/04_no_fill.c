#include <string.h>
void *keep;
void sum(char *p, int n) {
  for (int i = 0; i < n; i++) p[i] = 1;
}
void used(char *p, long n, long *out) {
  long i = 0;
  for (; i < n; i++) p[i] = 4;
  *out = i;
}
int main(void) {
  char buf[64];
  long o = 0;
  memset(buf, 5, 64);
  sum(buf, 10);
  used(buf, 20, &o);
  keep = buf;
  return (int)o + buf[0];
}
