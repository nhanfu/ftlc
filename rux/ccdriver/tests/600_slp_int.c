int printf(const char *, ...);
typedef unsigned int u32;
typedef unsigned long long u64;
#define ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))
__attribute__((noinline)) void qr(u32 *x) {
  for (int r = 0; r < 10; r++) {
    u32 a0 = x[0], a1 = x[1], a2 = x[2], a3 = x[3];
    u32 b0 = x[4], b1 = x[5], b2 = x[6], b3 = x[7];
    u32 c0 = x[8], c1 = x[9], c2 = x[10], c3 = x[11];
    x[0] = a0 + b0; x[1] = a1 + b1; x[2] = a2 + b2; x[3] = a3 + b3;
    x[8] = ROTL(c0 ^ x[0], 16); x[9] = ROTL(c1 ^ x[1], 16); x[10] = ROTL(c2 ^ x[2], 16); x[11] = ROTL(c3 ^ x[3], 16);
    x[4] = ROTL(b0 ^ x[8], 12); x[5] = ROTL(b1 ^ x[9], 12); x[6] = ROTL(b2 ^ x[10], 12); x[7] = ROTL(b3 ^ x[11], 12);
  }
}
__attribute__((noinline)) void imix(u32 *d, const u32 *a, const u32 *b, u32 k) {
  d[0] = (a[0] * b[0]) + k;
  d[1] = (a[1] * b[1]) + k;
  d[2] = (a[2] * b[2]) + k;
  d[3] = (a[3] * b[3]) + k;
}
__attribute__((noinline)) void mul64(u64 *d, const u64 *a, const u64 *b) {
  for (int i = 0; i < 64; i += 4) {
    d[i + 0] += (a[i + 0] & 0xffffffffu) * (b[i + 0] & 0xffffffffu);
    d[i + 1] += (a[i + 1] & 0xffffffffu) * (b[i + 1] & 0xffffffffu);
    d[i + 2] += (a[i + 2] & 0xffffffffu) * (b[i + 2] & 0xffffffffu);
    d[i + 3] += (a[i + 3] & 0xffffffffu) * (b[i + 3] & 0xffffffffu);
  }
}
__attribute__((noinline)) void x64(u64 *d, const u64 *a, const u64 *b, int n) {
  for (int i = 0; i < n; i += 4) {
    d[i + 0] = (a[i + 0] ^ b[i + 0]) << 7;
    d[i + 1] = (a[i + 1] ^ b[i + 1]) << 7;
    d[i + 2] = (a[i + 2] ^ b[i + 2]) << 7;
    d[i + 3] = (a[i + 3] ^ b[i + 3]) << 7;
  }
}
int main(void) {
  u32 x[12], d[4];
  u64 p[64], q[64], s[64];
  for (int i = 0; i < 12; i++) x[i] = i * 0x9e3779b9u + 7;
  for (int i = 0; i < 64; i++) { p[i] = i * 0x9e3779b97f4a7c15ull; q[i] = ~p[i] + i; s[i] = i; }
  qr(x);
  for (int i = 0; i < 12; i++) printf("%u ", x[i]);
  printf("\n");
  imix(d, x, x + 4, 12345);
  printf("%u %u %u %u\n", d[0], d[1], d[2], d[3]);
  mul64(s, p, q);
  u64 h = 0;
  for (int i = 0; i < 64; i++) h = h * 31 + s[i];
  printf("%llu\n", h);
  x64(s, p, q, 64);
  h = 0;
  for (int i = 0; i < 64; i++) h = h * 31 + s[i];
  printf("%llu\n", h);
  return 0;
}
