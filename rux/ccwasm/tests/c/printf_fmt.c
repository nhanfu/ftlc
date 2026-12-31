#include <stdio.h>
int main(void) {
  printf("%e %E %g %G\n", 3.14159265358979, 3141.59265358979, 3.14159265358979, 1e-7);
  printf("%#x|%#X|%#o|%#x|%#o\n", 0, 0, 0, 255, 8);
  printf("%p %p\n", (void *)0, (void *)123);
  printf("%g %g %g\n", 100000.0, 1000000.0, 0.0001);
  printf("%.0f %.0f %.0f\n", 0.5, 1.5, 2.5);
  return 0;
}
