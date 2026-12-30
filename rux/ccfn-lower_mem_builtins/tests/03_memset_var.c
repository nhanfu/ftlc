#include <string.h>
void f(char *d, int c, int k) {
  memset(d, c, 12);
  memset(d + 1, c, 3);
  memset(d, c, 2);
  memset(d, c, 1);
  memset(d, c, 0);
  memset(d, k, 33);
}
int main(int argc, char **argv) {
  char buf[256];
  f(buf, argv[0][0], argc);
  return buf[0];
}
