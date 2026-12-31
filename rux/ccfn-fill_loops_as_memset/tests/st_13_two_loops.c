#include <string.h>
void *keep;
void two(char *p, char *q, long n) {
  for (long i = 0; i < n; i++) p[i] = 1;
  for (long i = 0; i < n; i++) q[i] = q[i] + 2;
}
int main(void) {
  char buf[64];
  char out[64];
  memset(buf, 0, 64);
  memset(out, 0, 64);
  two(buf, out, 20);
  keep = buf;
  keep = out;
  return buf[4] + out[4];
}
