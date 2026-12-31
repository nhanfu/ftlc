#include <string.h>
void *keep;
void fill_u(char *p, unsigned long n) {
  for (unsigned long i = 0; i < n; i++) p[i] = 6;
}
void fill_u_int(char *p, unsigned int n) {
  for (unsigned int i = 0; i < n; i++) p[i] = 6;
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  fill_u(buf, 30);
  fill_u_int(buf, 12);
  keep = buf;
  return buf[2];
}
