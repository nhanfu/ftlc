#include <stdio.h>
static int count(int v) {
  int n = 0;
  switch (v) {
    case 1: n += 1;
    case 2: n += 10;
    default: n += 100;
    case 3: n += 1000;
      break;
    case 4: n += 5;
  }
  return n;
}
int main(void) {
  int v;
  for (v = 0; v <= 5; v++) printf("%d:%d\n", v, count(v));
  return 0;
}
