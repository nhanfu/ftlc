#include <stdio.h>
#include <stdint.h>

typedef struct {
  unsigned a : 3;
  unsigned b : 5;
  signed c : 4;
  unsigned d : 20;
} Packed;

static uint32_t rotl32(uint32_t x, int n) {
  return (x << n) | (x >> (32 - n));
}

static uint32_t rotr32(uint32_t x, int n) {
  return (x >> n) | (x << (32 - n));
}

static uint64_t rotl64(uint64_t x, int n) {
  return (x << n) | (x >> (64 - n));
}

static uint32_t bswap32(uint32_t x) { return ((x & 0xffu) << 24) | ((x & 0xff00u) << 8) | ((x >> 8) & 0xff00u) | ((x >> 24) & 0xffu); }

static unsigned bitrev8(unsigned x) {
  x = ((x & 0x55u) << 1) | ((x >> 1) & 0x55u);
  x = ((x & 0x33u) << 2) | ((x >> 2) & 0x33u);
  x = ((x & 0x0fu) << 4) | ((x >> 4) & 0x0fu);
  return x;
}

static int popcount32(uint32_t x) {
  int n = 0;
  while (x) { x &= x - 1; n++; }
  return n;
}

static int clz32(uint32_t x) {
  if (x == 0) return 32;
  int n = 0;
  for (uint32_t m = 1u << 31; (x & m) == 0; m >>= 1) n++;
  return n;
}

int main(void) {
  uint32_t vals[] = {0u, 1u, 0x80000000u, 0xdeadbeefu, 0x12345678u, 0xffffffffu};
  for (int i = 0; i < 6; i++) {
    uint32_t v = vals[i];
    printf("%08x %08x %d %d %lu\n", rotl32(v, 7), rotr32(v, 11), popcount32(v), clz32(v),
           (unsigned long)((uint64_t)v * 0x9e3779b97f4a7c15UL >> 32));
  }
  uint64_t z = 0x0123456789abcdefULL;
  for (int i = 0; i < 8; i++) {
    z = rotl64(z, 13) ^ (z >> 7) ^ ((uint64_t)i << 56);
    printf("%016llx\n", (unsigned long long)z);
  }
  unsigned char b = 0xb2;
  printf("rev=%02x %02x\n", bitrev8(b), bswap32(0x11223344u));
  Packed p;
  p.a = 5; p.b = 21; p.c = -3; p.d = 0xabcde;
  printf("packed %u %u %d %u %zu\n", p.a, p.b, p.c, p.d, sizeof(Packed));
  p.b += 15;
  p.c -= 6;
  printf("packed2 %u %u %d %u\n", p.a, p.b, p.c, p.d);
  int8_t s8 = -128;
  uint8_t u8 = 255;
  int16_t s16 = -32768;
  uint16_t u16 = 65535;
  printf("narrow %d %d %d %d %d %d\n", (int)s8, (int)(s8 >> 3), (int)(u8 >> 3),
         (int)(s16 / 3), (int)(u16 / 3), (int)(int)(signed char)u8);
  int64_t a = -9223372036854775807LL;
  int64_t b64 = 999999999999LL;
  printf("div %lld %lld %lld %lld\n", (long long)(a / b64), (long long)(a % b64),
         (long long)(a >> 17), (long long)((uint64_t)a >> 17));
  return 0;
}
