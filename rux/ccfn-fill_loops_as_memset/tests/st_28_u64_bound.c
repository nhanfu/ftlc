#include <string.h>
#include <stdint.h>
void *keep;
void fill_u64(char *p, uint64_t n) {
  for (uint64_t i = 0; i < n; i++) p[i] = (char)0xab;
}
void fill_u64_neg(char *p, uint64_t n) {
  for (uint64_t i = 0; i < n; i++) p[i] = -3;
}
int main(void) {
  char buf[64];
  memset(buf, 1, 64);
  fill_u64(buf, 40);
  fill_u64_neg(buf, 9);
  keep = buf;
  return buf[1];
}
