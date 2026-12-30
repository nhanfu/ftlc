#include <stdio.h>
#include <string.h>
struct rec { char tag[4]; int v; double d; };
int main(void) {
  struct rec a = {"abc", 5, 1.5}, b;
  b = a;
  b.v++;
  printf("%d %d %d\n", memcmp(&a, &b, sizeof a) != 0, a.v, b.v);
  printf("%s %d\n", b.tag, strcmp(a.tag, b.tag));
  memset(&b, 0, sizeof b);
  printf("%d %.1f\n", b.v, b.d);
  return 0;
}
