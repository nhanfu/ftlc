#include <stdio.h>
int main(void) {
  printf("[%10.3f]\n", 3.14159);
  printf("[%-8.2f]\n", 2.5);
  printf("[%+f]\n", 1.0);
  printf("[%08.2f]\n", -3.7);
  printf("[% .1f]\n", 0.25);
  printf("[%.0f] [%.0f]\n", 0.5, 1.5);
  printf("[%*.*f]\n", 9, 2, 6.125);
  return 0;
}
