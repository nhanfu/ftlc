#include <stdio.h>
int main(void){
  volatile unsigned long long v = 0x0123456789abcdefULL; volatile double d = -2.5; volatile float f = -0.0f; char a[16], b[16];
  __builtin_memset(a, 'x', 15); a[15] = 0; __builtin_memcpy(b, a, 16); __builtin_memmove(b + 1, b, 8);
  printf("%d %d %d\n", __builtin_popcount((unsigned)v), __builtin_popcountl(v), __builtin_popcountll(v));
  printf("%x %x %llx\n", (unsigned)__builtin_bswap16((unsigned short)v), __builtin_bswap32((unsigned)v), __builtin_bswap64(v));
  printf("%.2f %.2f %d %d %s\n", __builtin_fabs(d), (double)__builtin_fabsf(f), __builtin_memcmp(a, b, 8), (int)__builtin_strlen(b), b);
  return 0;
}
