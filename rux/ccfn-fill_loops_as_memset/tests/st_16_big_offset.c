#include <string.h>
void *keep;
void far_back(char *p, long n) {
  for (long i = 0; i < n; i++) p[i - 100000000000000000L] = 1;
}
void near_fill(char *p, long n) {
  for (long i = 0; i < n; i++) p[i + 4294967296L] = 1;
}
int main(void) {
  char buf[64];
  memset(buf, 0, 64);
  far_back(buf + 100000000000000000L, 0);
  near_fill(buf, 0);
  keep = buf;
  return buf[0];
}
