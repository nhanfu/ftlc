#include <stdio.h>
static int digits(int i) { const int t[10] = {0,1,2,3,4,5,6,7,8,9}; return t[i % 10]; }
int f(int i) { int t[4] = {10, 20, 30, 40}; return t[i & 3]; }
int g(int i) { short t[8] = {1,-2,3,-4,5,-6,7,-8}; return t[i & 7]; }
int h(int i) { unsigned char t[6] = {200, 100, 50, 25, 12, 6}; return t[(unsigned)i % 6]; }
long k(int i) { long t[3] = {-1, 1L << 40, 0x123456789L}; return t[(unsigned)i % 3]; }
int same(int i) { int a[4] = {10, 20, 30, 40}; return a[(i + 1) & 3]; }
int main(void) {
  long s = 0;
  for (int i = 0; i < 40; i++) {
    s = s * 7 + f(i) + g(i) * 100 + h(i) + k(i) + same(i) * 3 + digits(i);
  }
  printf("%ld %d %d %d %ld %d %d\n", s, f(2), g(5), h(7), k(1), same(0), digits(123));
  return 0;
}
