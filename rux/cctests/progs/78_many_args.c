#include <stdio.h>
static long f(long a, long b, long c, long d, long e, long g, long h, long i, long j) {
  return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * g + 7 * h + 8 * i + 9 * j;
}
static double mix(int a, double b, int c, double d, int e, double f2, int g, double h, int i, double j, double k, double l) {
  return a + b * 2 + c * 3 + d * 4 + e * 5 + f2 * 6 + g * 7 + h * 8 + i * 9 + j * 10 + k * 11 + l * 12;
}
int main(void) {
  printf("%ld\n", f(1, 2, 3, 4, 5, 6, 7, 8, 9));
  printf("%.2f\n", mix(1, 1.5, 2, 2.5, 3, 3.5, 4, 4.5, 5, 5.5, 6.5, 7.5));
  return 0;
}
