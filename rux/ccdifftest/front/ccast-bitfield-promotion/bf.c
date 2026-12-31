#include <stdio.h>
struct G { unsigned bu : 7; };
int main(void) {
  struct G g; g.bu = 0;
  printf("%d\n", g.bu - 1 < 0);
  printf("%d\n", ~g.bu < 0);
  printf("%d\n", g.bu > -1);
  return 0;
}
