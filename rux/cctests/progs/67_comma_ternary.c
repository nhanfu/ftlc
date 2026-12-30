#include <stdio.h>
static int classify(int v) { return v < 0 ? -1 : v == 0 ? 0 : v < 10 ? 1 : 2; }
int main(void) {
  int a = 0, b, c;
  b = (a++, a += 5, a * 2);
  c = a > 3 ? b : a;
  printf("%d %d %d\n", a, b, c);
  printf("%d %d %d %d\n", classify(-4), classify(0), classify(7), classify(70));
  return 0;
}
