// long double in the printf functions that write to a stream, a file descriptor or a buffer, and in constants
#include <stdio.h>
#include <unistd.h>
int main(void) {
  long double x = 1.25L, y = 10.0L / 7;
  double d = 2.5;
  char a[200], b[16], c[64];
  sprintf(a, "%d %.10Lf %s %.6Lg %.2f %d", 7, x, "q", y, d, 9);
  int n = snprintf(b, sizeof b, "%Lf|%Lf", x, y);
  sprintf(c, "%*.*Lf|%+Le|%ld", 9, 3, y, x, 123456789012L);
  printf("%s\n%s %d\n%s\n", a, b, n, c);
  fprintf(stdout, "%.18Lg %c %.3Lf %d %d %d %d %d %d %d %.3Lf\n", y, 'k', x, 1, 2, 3, 4, 5, 6, 7, y);
  fflush(stdout);
  dprintf(1, "fd %.4Lf %d\n", x + y, 3);
  (void)fprintf(stdout, "%.1f %.1Lf %.1f\n", d, x, d);
  printf("%d\n", (int)(x * 4));
  return 0;
}
