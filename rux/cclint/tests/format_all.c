#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stddef.h>
typedef unsigned long u64;
struct s { int a; };
void g(char *s, int *ip, long *lp, float *fp, double *dp, short *hp, char *cp, void **pp, size_t n, ptrdiff_t d) {
  printf("100%%\n");
  printf("%");
  printf("abc %-5");
  printf("%5.3s %-10s %*s\n", s, s, 4, s);
  printf("%#x %+d % d %010.3f %+s\n", 1, 2, 3, 1.0, s);
  printf("%+x % u %05.3x\n", 1, 2, 3);
  printf("%zu %zd %td %jd %ju\n", n, n, d, 1L, 1UL);
  printf("%d\n", n);
  printf("%u %lu\n", sizeof(int), sizeof(long) * 2);
  size_t k = 4;
  printf("%d %i\n", k, k);
  printf("%Lf %lf %f\n", 1.0, 2.0, s);
  printf("%q %y\n", 1, 2);
  printf("%d %d %d\n", 1);
  printf("%d\n", 1, 2, 3);
  printf("no args\n", 1);
  printf("%c %lc %ls\n", "a", 1, s);
  printf("%n %hn %ln\n", ip, hp, ip);
  printf("%p %p\n", 3, s);
  printf("%d %s\n", (char)1, (char *)0);
  printf("%hd %hhd %hu\n", 70000, 'a', s);
  printf("%lld %llu %Ld\n", 1L, 2UL, 3LL);
  printf("%ld %lu\n", 3LL, 4ULL);
  printf("%5$d\n", 1);
  printf("abc" " %d" " def\n", s);
  printf("\t\x41 %s\n", 10);
  printf("%s\n", NULL);
  printf("%d\n", NULL);
  printf("%d %d\n", INT_MAX, EOF);
  printf("%ld\n", sizeof(struct s));
  fprintf(stderr, "%s\n", 5);
  sprintf(s, "%d", s);
  snprintf(s, n, "%s", 7);
  snprintf(s, sizeof s, "%ld", strlen(s) + 1);
  scanf("%d %ld %f %lf %hd", ip, lp, fp, dp, hp);
  scanf("%ld %d %lf %f %d", ip, lp, fp, dp, hp);
  scanf("%s %c %[a-z] %*d %5s", s, cp, cp, s);
  scanf("%p %n %m[a-z] %ms", pp, ip, &s, &s);
  sscanf(s, "%d", &n);
  fscanf(stdin, "%u %s", ip, ip);
  scanf("%Lf %lld %zu", dp, lp, &n);
  scanf("%d", ip, lp);
  scanf("%y", ip);
  printf("%d and %s and %u\n", 1.5, 2.5, 3.5);
  printf("%f\n", 1);
  printf("%5.2f %e\n", ip, 'c');
}
int INT_MAX_probe(void) { return 0; }
