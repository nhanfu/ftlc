#include <stdio.h>
void f(unsigned u, unsigned long long q){
  printf("%s", __builtin_rotateleft8(u,1));
  printf("%s", __builtin_rotateleft16(u,1));
  printf("%s", __builtin_rotateleft32(u,1));
  printf("%s", __builtin_rotateright64(q,1));
  printf("%s", __builtin_ftl_mulhi_u64(q,q));
  printf("%s", __builtin_ftl_mulhi_s64(q,q));
}
