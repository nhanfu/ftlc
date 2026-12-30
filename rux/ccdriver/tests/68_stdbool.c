#include <stdbool.h>
#include <stdio.h>
static bool is_even(int x) { return x % 2 == 0; }
int main(void) {
  bool t = true, f = false;
  bool a = t && !f;
  bool b = (1 > 2) || (3 == 3);
  int count = 0;
  for (int i = 0; i < 10; i++) if (is_even(i)) count++;
  printf("%d %d %d %d %d %d %d\n", (int)t, (int)f, (int)a, (int)b, count, (int)sizeof(bool), (bool)5);
  return a && b && count == 5 ? 0 : 1;
}
