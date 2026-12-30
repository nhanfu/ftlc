#include <stdio.h>
struct p { unsigned char a : 2; unsigned char b : 6; unsigned short c : 10; unsigned short d : 6; long e : 40; };
int main(void) {
  struct p v;
  unsigned long long sum = 0;
  int i;
  v.a = 1; v.b = 33; v.c = 1000; v.d = 63; v.e = -123456789012L;
  printf("%u %u %u %u %ld\n", v.a, v.b, v.c, v.d, v.e);
  for (i = 0; i < 64; i++) {
    v.b = (unsigned char)i;
    v.c = (unsigned short)(i * 17);
    sum += v.b * 3u + v.c;
  }
  printf("%llu %d\n", sum, (int)sizeof(struct p) >= 8);
  return 0;
}
