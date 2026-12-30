#include <stdio.h>
int main(void) {
  double xs[] = {0.0, 1.0, 123456.789, 0.000123, -2.5e10, 1e-300};
  int i;
  for (i = 0; i < 6; i++) {
    printf("%e\n", xs[i]);
    printf("%g\n", xs[i]);
    printf("%.3E\n", xs[i]);
    printf("%G\n", xs[i]);
  }
  return 0;
}
