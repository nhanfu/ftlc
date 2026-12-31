#include <stdio.h>
#include <stdlib.h>
struct s { int a; long *p; };
long g(void);
void f(int i, long l, struct s v, struct s *q, int *ip, int arr[], double d, char c, unsigned char uc, short sh, float fl, unsigned u) {
  printf("%s", i);
  printf("%s", i + 1);
  printf("%s", -i);
  printf("%s", !i);
  printf("%s", *ip);
  printf("%s", &i);
  printf("%s", g());
  printf("%s", (long)i);
  printf("%s", v.a);
  printf("%s", q->a);
  printf("%s", arr[1]);
  printf("%s", i ? l : l);
  printf("%s", i++);
  printf("%s", ++i);
  printf("%s", i = 2);
  printf("%s", 5);
  printf("%s", sizeof(int));
  printf("%s", 'x');
  printf("%s", 1.5);
  printf("%s", c);
  printf("%s", uc);
  printf("%s", sh);
  printf("%s", fl);
  printf("%s", u);
  printf("%s", (i));
  printf("%s", i == 2);
  printf("%s", i && l);
  printf("%s", abs(i));
  printf("%s", i += 2);
  printf("%s", (i, l));
  printf("%d", "hi");
  printf("%d", ip);
  printf("%d", q);
  printf("%d", v);
}
