#include <string.h>
void *keep;
static char g[64];
void fill_global(void) {
  for (long i = 5; i < 60; i++) g[i] = 0x7f;
}
void fill_const(char *p) {
  for (long i = 0; i < 64; i++) p[i] = 4;
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  memset(g, 2, 64);
  fill_global();
  fill_const(buf);
  keep = buf;
  keep = g;
  return g[6] + buf[9];
}
