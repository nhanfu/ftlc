#include <string.h>
void *keep;
long split(char *p, long n) {
  long i = 0;
  for (; i < n; i++) p[i] = 1;
  for (long j = i; j < 40; j++) p[j] = 2;
  return i;
}
int main(void) {
  char buf[64];
  memset(buf, 0, 64);
  long r = split(buf, 12);
  keep = buf;
  return (int)r + buf[30];
}
