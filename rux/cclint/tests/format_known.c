#include <stdio.h>
void f(char *s, long l, int i, unsigned u, long long q, char c, short h, unsigned char uc) {
  printf("%ld", s[0] + i);
  printf("%ld", s[0] + 1);
  printf("%ld", c + i);
  printf("%ld", s[0] + c);
  printf("%ld", *s + i);
  printf("%d", s[0] + u);
  printf("%d", i + l);
  printf("%d", u + i);
  printf("%ld", s[0] + u);
  printf("%d", s[0] * q);
  printf("%ld", -s[0]);
  printf("%ld", ~c);
  printf("%ld", -s[1] + 1);
  printf("%ld", s[0] << 2);
  printf("%ld", c << 2);
  printf("%ld", i ? s[0] : s[1]);
  printf("%ld", i ? c : i);
  printf("%ld", s[0] & 15);
  printf("%ld", h + h);
  printf("%ld", uc + i);
  printf("%ld", s[0]);
  printf("%ld", *s);
  printf("%ld", i++ + 1);
  printf("%ld", (i = 2) + 1);
  printf("%s", s[0] + i);
  printf("%ld", u + 1);
  printf("%ld", u + i);
  printf("%ld", s[0] + 1u);
}
