#include <stdio.h>
#include <string.h>

struct sha_ctx {
  unsigned int h[8];
  unsigned long n;
  unsigned char b[64];
};

static const unsigned int sha_k[64] = {
  0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
  0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
  0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
  0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
  0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
  0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
  0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
  0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
};

static unsigned int ror32(unsigned int x, int k) {
  return (x >> k) | (x << (32 - k));
}

static void sha_block(unsigned int *h, const unsigned char *p, unsigned long n) {
  for (; n; --n, p += 64) {
    unsigned int w[64];
    unsigned int a = h[0], b = h[1], c = h[2], d = h[3];
    unsigned int e = h[4], f = h[5], g = h[6], k = h[7];
    for (int i = 0; i < 16; ++i)
      w[i] = ((unsigned int)p[4 * i] << 24) | ((unsigned int)p[4 * i + 1] << 16)
           | ((unsigned int)p[4 * i + 2] << 8) | (unsigned int)p[4 * i + 3];
    for (int i = 16; i < 64; ++i) {
      unsigned int x = w[i - 15], y = w[i - 2];
      w[i] = w[i - 16] + w[i - 7]
           + (ror32(x, 7) ^ ror32(x, 18) ^ (x >> 3))
           + (ror32(y, 17) ^ ror32(y, 19) ^ (y >> 10));
    }
    for (int i = 0; i < 64; ++i) {
      unsigned int s1 = ror32(e, 6) ^ ror32(e, 11) ^ ror32(e, 25);
      unsigned int ch = (e & f) ^ ((~e) & g);
      unsigned int t1 = k + s1 + ch + sha_k[i] + w[i];
      unsigned int s0 = ror32(a, 2) ^ ror32(a, 13) ^ ror32(a, 22);
      unsigned int maj = (a & b) ^ (a & c) ^ (b & c);
      unsigned int t2 = s0 + maj;
      k = g; g = f; f = e; e = d + t1;
      d = c; c = b; b = a; a = t1 + t2;
    }
    h[0] += a; h[1] += b; h[2] += c; h[3] += d;
    h[4] += e; h[5] += f; h[6] += g; h[7] += k;
  }
}

static void sha_init(struct sha_ctx *s) {
  static const unsigned int iv[8] = {
    0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
    0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u
  };
  for (int i = 0; i < 8; ++i) s->h[i] = iv[i];
  s->n = 0;
}

static void sha_update(struct sha_ctx *s, const void *data, unsigned long len) {
  const unsigned char *p = (const unsigned char *)data;
  unsigned long used = s->n & 63;
  s->n += len;
  if (used) {
    unsigned long take = 64 - used < len ? 64 - used : len;
    for (unsigned long i = 0; i < take; ++i) s->b[used + i] = p[i];
    p += take; len -= take; used += take;
    if (used < 64) return;
    sha_block(s->h, s->b, 1);
  }
  sha_block(s->h, p, len >> 6);
  p += len & ~63UL;
  for (unsigned long i = 0; i < (len & 63); ++i) s->b[i] = p[i];
}

static void sha_final(struct sha_ctx *s, unsigned char *out) {
  unsigned long used = s->n & 63, bits = s->n * 8;
  s->b[used++] = 0x80;
  if (used > 56) {
    while (used < 64) s->b[used++] = 0;
    sha_block(s->h, s->b, 1);
    used = 0;
  }
  while (used < 56) s->b[used++] = 0;
  for (int i = 0; i < 8; ++i) s->b[56 + i] = (unsigned char)(bits >> (56 - 8 * i));
  sha_block(s->h, s->b, 1);
  for (int i = 0; i < 32; ++i) out[i] = (unsigned char)(s->h[i >> 2] >> (24 - 8 * (i & 3)));
}

static void print_hex(const unsigned char *h) {
  for (int i = 0; i < 32; ++i) printf("%02x", h[i]);
  printf("\n");
}

int main(void) {
  const char *msgs[4] = {"", "abc", "The quick brown fox jumps over the lazy dog",
                         "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"};
  unsigned char h[32];
  for (int k = 0; k < 4; ++k) {
    struct sha_ctx s;
    sha_init(&s);
    sha_update(&s, msgs[k], (unsigned long)strlen(msgs[k]));
    sha_final(&s, h);
    print_hex(h);
  }
  unsigned char buf[8192];
  for (int i = 0; i < 8192; ++i) buf[i] = (unsigned char)(i * 37 + 11);
  struct sha_ctx s;
  sha_init(&s);
  for (int r = 0; r < 200; ++r) sha_update(&s, buf, 8192);
  sha_final(&s, h);
  print_hex(h);
  return 0;
}
