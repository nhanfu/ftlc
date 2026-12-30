#include <string.h>
char *f(char *d, const char *s, int n) {
  char *q = memcpy(d, s, 8);
  char *r = memset(q + 1, 7, 5);
  char *m = memmove(r, s, 3);
  char *z = memcpy(m, s, 0);
  return z + n;
}
int main(int argc, char **argv) {
  char buf[64];
  return f(buf, argv[0], argc)[0];
}
