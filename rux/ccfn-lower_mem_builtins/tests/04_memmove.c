#include <string.h>
void f(char *d, const char *s, long n) {
  memmove(d, s, 7);
  memmove(d + 2, s, 3);
  memmove(d, s, 32);
  memmove(d, s, 33);
  memmove(d, s, n);
  memmove(d, s, 0);
}
int main(int argc, char **argv) {
  char buf[256];
  f(buf, argv[0], argc);
  return buf[0];
}
