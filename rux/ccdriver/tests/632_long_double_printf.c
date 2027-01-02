#include <stdio.h>
#include <stdlib.h>
int main(void) {
  long double x = strtold("1.5", 0), y = 1.0L / 3;
  printf("%Lf %d %.20Lg %f %Le %s %La\n", x, 7, y, 2.5, x * 1000, "s", y);
  printf("%-12.3Lf|%+Lg|%*.*Lf\n", x, -y, 10, 4, y);
  long double z; if (sscanf("2.25", "%Lf", &z) == 1) printf("%Lg\n", z);
  return 0;
}
