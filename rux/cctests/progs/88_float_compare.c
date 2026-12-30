#include <stdio.h>
int main(void) {
  volatile double z = 0.0;
  double nan_v = z / z;
  double inf_v = 1.0 / z;
  printf("%d %d %d\n", nan_v == nan_v, nan_v != nan_v, nan_v < 1.0);
  printf("%d %d\n", inf_v > 1e308, -inf_v < -1e308);
  printf("%f %f\n", inf_v, -inf_v);
  printf("%d\n", (int)(0.1 + 0.2 == 0.3));
  printf("%.17g\n", 0.1 + 0.2);
  return 0;
}
