#include <string.h>
void f(char *d, int c, int n) {
  memset(d, c, 0);
  memset(d, c, n);
  memset(d, 0, 8);
  memset(d, 0x80, 16);
  memcpy(d, d + 1, 0);
}
int main(int argc, char **argv) {
  char buf[64];
  f(buf, argv[0][0], argc);
  return buf[1];
}
