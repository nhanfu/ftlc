#include <stddef.h>
int f(size_t n, ptrdiff_t d) {
  return (int)(n + (size_t)d);
}
int main(void) {
  return f(sizeof(int), (ptrdiff_t)-1);
}
