#include <string.h>
struct S { int a[20]; };
void f(char *d, const char *s, struct S *p, long n) {
  memcpy(d, s, 16);
  memcpy(d + 16, s + 3, 3);
  memcpy(p, s, 128);
  memcpy(p, s, 129);
  memcpy(d, s, n);
  memcpy(d, s, 1);
}
int main(int argc, char **argv) {
  char buf[256]; struct S s;
  f(buf, argv[0], &s, argc);
  return buf[0];
}
