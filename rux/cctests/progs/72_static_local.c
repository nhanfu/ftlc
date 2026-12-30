#include <stdio.h>
static int next_id(void) { static int id = 100; return id++; }
static const char *label(int n) { static char buf[32]; sprintf(buf, "item-%03d", n); return buf; }
int main(void) {
  int i;
  for (i = 0; i < 3; i++) printf("%d\n", next_id());
  printf("%s\n", label(7));
  printf("%s\n", label(42));
  return 0;
}
