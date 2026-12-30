#include <string.h>
struct S { int a[20]; };
void f(char *d, struct S *p) {
  memset(d + 16, 0, 20);
  memset(p, 1, 13);
  memset(d, 0x81, 7);
  memset(d, 255, 64);
  memset(d, 3, 2);
  memset(d, 9, 1);
  memset(d, 5, 65);
}
int main(int argc, char **argv) {
  char buf[256]; struct S s;
  f(buf, &s);
  return buf[0] + argc;
}
