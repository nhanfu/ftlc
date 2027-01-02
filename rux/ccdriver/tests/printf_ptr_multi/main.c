// a pointer to printf and its kin is one value in every unit, and calls through it work across units
#include <stdio.h>
#include <string.h>
typedef int (*pr)(const char *, ...);
pr gp = printf;
int (*gf)(FILE *, const char *, ...) = fprintf;
int (*gs)(char *, const char *, ...) = sprintf;
int (*gn)(char *, size_t, const char *, ...) = snprintf;
void check(pr p, int (*f)(FILE *, const char *, ...));
void check2(void *s, void *n);
int main(void) {
  char b[32];
  check(gp, gf); check(printf, fprintf);
  check2((void *)gs, (void *)gn);
  gs(b, "%d", 7); gn(b + 1, 8, "%d-%s", 8, "x"); gp("%s %d\n", b, printf == gp);
  return 0;
}
