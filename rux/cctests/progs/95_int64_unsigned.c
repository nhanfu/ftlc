#include <stdio.h>
#include <stdint.h>
#include <limits.h>

static unsigned long long mix64(unsigned long long x) {
  x ^= x >> 33;
  x *= 0xff51afd7ed558ccdULL;
  x ^= x >> 33;
  x *= 0xc4ceb9fe1a85ec53ULL;
  x ^= x >> 33;
  return x;
}

static long long sdiv(long long a, long long b) { return a / b; }
static long long srem(long long a, long long b) { return a % b; }

static int switch64(long long x) {
  switch (x) {
    case -9223372036854775807LL: return 1;
    case -4294967296LL: return 2;
    case -1LL: return 3;
    case 0LL: return 4;
    case 4294967295LL: return 5;
    case 4294967296LL: return 6;
    case 9223372036854775807LL: return 7;
    default: return 9;
  }
}

int main(void) {
  unsigned long long a = 0x123456789abcdef0ULL;
  unsigned long long b = 0xfedcba9876543211ULL;
  printf("add %llx %llx\n", a + b, a - b);
  printf("mul %llx %llx\n", a * b, mix64(a ^ b));
  printf("div %llu %llu %llu %llu\n", a / b, a % b, b / 1234567ULL, b % 1234567ULL);
  unsigned int c = 0xdeadbeefU, d = 0x80000001U;
  printf("u32 %u %u %u %u\n", c + d, c - d, c / 37U, c % 37U);
  printf("shift %llx %llx %llx %llx\n", a << 13, a >> 13, b << 47, b >> 47);
  long long s = -9000000000000000000LL;
  unsigned long long us = (unsigned long long)s;
  printf("cast %lld %llu %llu\n", (long long)us, us, (unsigned long long)(int)-1);
  printf("cmp %d %d %d %d %d %d\n", a < b, a <= b, a > b, a >= b, a == b, a != b);
  printf("scmp %d %d %d %d\n", s < -1LL, s > LLONG_MIN, (long long)a < 0, (long long)a > 0);
  printf("sdiv %lld %lld %lld %lld\n", sdiv(s, 7), srem(s, 7), sdiv(123456789012345LL, -1000000LL),
         srem(123456789012345LL, -1000000LL));
  long long vals[] = {LLONG_MIN + 1, -4294967296LL, -1, 0, 4294967295LL, 4294967296LL, LLONG_MAX};
  for (int i = 0; i < 7; i++) printf("%d", switch64(vals[i]));
  printf("\n");
  unsigned long long h = 1469598103934665603ULL;
  for (int i = 0; i < 100; i++) {
    h ^= (unsigned long long)(i * 2654435761U);
    h *= 1099511628211ULL;
    h ^= h >> 29;
  }
  printf("hash %llu\n", h);
  int8_t i8 = (int8_t)0x85;
  uint8_t u8 = (uint8_t)0x85;
  int16_t i16 = (int16_t)0x8001;
  uint16_t u16 = (uint16_t)0x8001;
  int32_t i32 = (int32_t)0xf0000001u;
  uint32_t u32 = 0xf0000001u;
  printf("width %d %u %d %u %d %u\n", i8, u8, i16, u16, i32, u32);
  printf("promo %llu %llu %llu\n", (unsigned long long)i8, (unsigned long long)u8,
         (unsigned long long)u32);
  return 0;
}
