#include <string.h>
size_t my_len(const char *s) {
  size_t n = 0;
  while (*s) { n++; s++; }
  return n;
}
int main(void) {
  char buf[8];
  strcpy(buf, "abcd");
  return (int)my_len(buf) + strcmp(buf, "abcd");
}
