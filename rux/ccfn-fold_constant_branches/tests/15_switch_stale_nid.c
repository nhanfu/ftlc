#include <stdio.h>
int f(int x) {
  switch (0) { case 0: break; case 1: x++; }
  if (x) x++;
  return x;
}
int main(void) {
  int st = 0, i = 0;
  do {
    switch (i) {
    case 0: break;
    case 1: ++st;
    }
  } while (++i < 2);
  printf("%d %d\n", f(0), st);
  return 0;
}
