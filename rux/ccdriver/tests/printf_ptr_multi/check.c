#include <stdio.h>
typedef int (*pr)(const char *, ...);
void check(pr p, int (*f)(FILE *, const char *, ...)) { printf("%d %d\n", p == printf, f == fprintf); p("via %d %s\n", 1, "p"); f(stdout, "via %.2f\n", 2.5); }
void check2(void *s, void *n) { printf("%d %d\n", s == (void *)sprintf, n == (void *)snprintf); }
