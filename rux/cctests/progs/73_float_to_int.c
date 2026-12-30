#include <stdio.h>
int main(void) {
  double xs[] = {2.9, -2.9, 0.999, -0.5, 1234567.875, -9999.99};
  int i;
  for (i = 0; i < 6; i++) {
    printf("%d %ld %u\n", (int)xs[i], (long)xs[i], (unsigned)(xs[i] > 0 ? xs[i] : 0.0));
  }
  printf("%lld\n", (long long)1e15);
  return 0;
}
