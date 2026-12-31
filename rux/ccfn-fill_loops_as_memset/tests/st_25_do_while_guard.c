#include <string.h>
void *keep;
void dw(char *p, long n) {
  long i = 0;
  if (n > 0) {
    do {
      p[i] = 0;
      i++;
    } while (i < n);
  }
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  dw(buf, 30);
  keep = buf;
  return buf[2];
}
