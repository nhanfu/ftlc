#include <stdio.h>
#include <limits.h>
#include <stdint.h>
int main(void){
  volatile int a = INT_MAX, b = -5; volatile unsigned u = 7; volatile long long ll = LLONG_MIN; volatile unsigned long long ull = ULLONG_MAX;
  int r; unsigned ur; long long lr; unsigned long long ulr; short sr; unsigned char cr; int o;
#define T(o_, r_, f) printf("%d " f "\n", o_, r_)
  o=__builtin_add_overflow(a,1,&r); T(o,r,"%d");
  o=__builtin_add_overflow(a,b,&r); T(o,r,"%d");
  o=__builtin_sub_overflow(b,a,&r); T(o,r,"%d");
  o=__builtin_mul_overflow(a,a,&r); T(o,r,"%d");
  o=__builtin_add_overflow(u,b,&ur); T(o,ur,"%u");
  o=__builtin_sub_overflow(u,8,&ur); T(o,ur,"%u");
  o=__builtin_add_overflow(u,b,&r); T(o,r,"%d");
  o=__builtin_mul_overflow(ll,-1,&lr); T(o,lr,"%lld");
  o=__builtin_mul_overflow(ll,1,&lr); T(o,lr,"%lld");
  o=__builtin_sub_overflow(ll,1,&lr); T(o,lr,"%lld");
  o=__builtin_add_overflow(ull,b,&ulr); T(o,ulr,"%llu");
  o=__builtin_add_overflow(ull,1,&ulr); T(o,ulr,"%llu");
  o=__builtin_mul_overflow(ull,b,&lr); T(o,lr,"%lld");
  o=__builtin_add_overflow(a,a,&lr); T(o,lr,"%lld");
  o=__builtin_add_overflow(b,200,&sr); T(o,sr,"%d");
  o=__builtin_mul_overflow(b,u,&cr); T(o,cr,"%d");
  o=__builtin_saddl_overflow(1,2,(long*)&lr); T(o,lr,"%lld");
  o=__builtin_umul_overflow(100000,100000,&ur); T(o,ur,"%u");
  volatile double d=2.0; volatile float f=-1.5f;
  printf("%llx %x %.3f %.3f\n", __builtin_bit_cast(unsigned long long, d), __builtin_bit_cast(unsigned, f), __builtin_bit_cast(double, ll), (double)__builtin_bit_cast(float, u));
  printf("%.3f %.1f %.1f %.1f %.1f %d %d\n", __builtin_sqrt(d), __builtin_floor(f), __builtin_fma(d,d,d), __builtin_copysign(d,f), __builtin_fmax(d,f), __builtin_abs(b), (int)__builtin_llabs(ll+1==0));
  printf("%d %d %d %d %d\n", __builtin_parity(a), __builtin_parityll(ull), __builtin_ffs(0), __builtin_ffsll(64), __builtin_clrsb(b));
  printf("%u %llu\n", __builtin_rotateleft32(a,3), __builtin_rotateright64(ull-1,4));
  printf("%llu %lld\n", __builtin_ftl_mulhi_u64(ull,ull), __builtin_ftl_mulhi_s64(ll,3));
  __builtin_puts("end");
  return 0;
}
