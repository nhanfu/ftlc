#include <stdio.h>
int main() {
  int s = 0;
  for (int i = 0; i < 5; i++) {
    if (i == 2) continue;
    if (i == 4) break;
    s += i;
  }
  int k = 0;
  while (k < 3) { s = s + k; k++; }
  printf("%d %d\n", s, k);
  return 0;
}
