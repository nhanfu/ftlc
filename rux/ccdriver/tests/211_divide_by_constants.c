#include <stdio.h>
#define N 40
static const int sd[] = {2,3,5,6,7,9,10,11,12,13,25,100,125,625,641,1000,1024,4096,7919,65535,65536,65537,1000000007,1073741824,2147483647};
static const int vals[N] = {0,1,-1,2,-2,3,-3,5,-5,6,-7,9,10,-10,11,99,100,-100,101,999,1000,-1001,4095,4096,-4097,65535,65536,-65537,123456789,-123456789,1000000006,1000000007,1000000008,2147483646,2147483647,-2147483647,-2147483647-1,-1073741825,715827883,-715827884};
#define SD(d) __attribute__((noinline)) int sq##d(int x){return x/d;} __attribute__((noinline)) int sr##d(int x){return x%d;} \
  __attribute__((noinline)) unsigned uq##d(unsigned x){return x/d##u;} __attribute__((noinline)) unsigned ur##d(unsigned x){return x%d##u;} \
  __attribute__((noinline)) long lq##d(long x){return x/d;} __attribute__((noinline)) unsigned long lr##d(unsigned long x){return x%d;}
SD(2) SD(3) SD(5) SD(6) SD(7) SD(9) SD(10) SD(11) SD(12) SD(13) SD(25) SD(100) SD(125) SD(625) SD(641) SD(1000) SD(1024) SD(4096) SD(7919) SD(65535) SD(65536) SD(65537) SD(1000000007) SD(1073741824) SD(2147483647)
int main(void) {
  unsigned long h = 1469598103934665603ul;
#define CHECK(d) for (int i = 0; i < N + 4000; i++) { int x = i < N ? vals[i] : (int)((unsigned)i * 2654435761u); \
    long w = (long)x * 1000003; h = (h ^ (unsigned)sq##d(x)) * 1099511628211ul; h = (h ^ (unsigned)sr##d(x)) * 1099511628211ul; \
    h = (h ^ uq##d((unsigned)x)) * 1099511628211ul; h = (h ^ ur##d((unsigned)x)) * 1099511628211ul; h = (h ^ (unsigned long)lq##d(w)) * 1099511628211ul; h = (h ^ lr##d((unsigned long)w)) * 1099511628211ul; } \
    printf("%d %lx\n", d, h);
  CHECK(2) CHECK(3) CHECK(5) CHECK(6) CHECK(7) CHECK(9) CHECK(10) CHECK(11) CHECK(12) CHECK(13) CHECK(25) CHECK(100) CHECK(125) CHECK(625) CHECK(641) CHECK(1000) CHECK(1024) CHECK(4096) CHECK(7919) CHECK(65535) CHECK(65536) CHECK(65537) CHECK(1000000007) CHECK(1073741824) CHECK(2147483647)
  return 0;
}
