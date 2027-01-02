// function values that meet in a Phi (both branches have calls, so no Select is made) compare equal to the function
#include <stdio.h>
#include <stdlib.h>
static int hits;
static void note(void) { hits++; }
int main(int argc, char **argv) {
  int (*gp)(const char *, ...) = printf;
  int (*either)(const char *, ...);
  int (*f)(const char *);
  if (argc > 5) { note(); either = 0; f = atoi; } else { note(); either = printf; f = puts; }
  printf("%d %d %d %d\n", either == printf, either == gp, f == puts, hits);
  either("%d\n", f("x"));
  return 0;
}
