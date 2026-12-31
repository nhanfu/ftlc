#include <stdio.h>
#include <stdlib.h>
#include <string.h>
long g(int);
void f(char *s, long l) {
  printf("%s", atoi(s));
  printf("%s", strlen(s));
  printf("%s", g(1));
  printf("%s", g(1) + 1);
  printf("%s", 1 + g(1));
  printf("%s", -g(1));
  printf("%ld", "x" + 1);
  printf("%d", l);
  printf("%d", strlen(s));
  printf("%d", s[0] + l);
  printf("%d %s %lu %zu %u %x %llu %hd %hhd %c %p %f", 1L, 2, sizeof s, l, 3UL, l, strlen(s), l, l, "a", 5, 1);
  int n; scanf("%d %s %ld", &s, &s, &n);
  printf("%y %", 1);
  printf("%*d %.*s", l, 1, l, s);
  printf("%+u %05.2d", 1u, 2);
  fprintf(stderr, "%d\n", "z");
}
