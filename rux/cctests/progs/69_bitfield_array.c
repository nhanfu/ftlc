#include <stdio.h>
struct flags { unsigned on : 1; unsigned level : 3; int delta : 4; };
struct flags tab[5];
int main(void) {
  int i;
  for (i = 0; i < 5; i++) {
    tab[i].on = i & 1;
    tab[i].level = (unsigned)i * 3u;
    tab[i].delta = i - 3;
  }
  for (i = 0; i < 5; i++)
    printf("%u %u %d\n", tab[i].on, tab[i].level, tab[i].delta);
  return 0;
}
