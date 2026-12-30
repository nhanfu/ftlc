int printf(const char *fmt, ...);
unsigned int gu = 0x12345678u;
int main(void) {
  unsigned int a[4] = { 0xffffffffu, 0x80000001u, 0x0f0f0f0fu, 0x12345678u };
  unsigned int r = 0;
  for (int i = 0; i < 4; i++) {
    a[i] ^= gu;
    a[i] <<= (i + 1);
    a[i] |= 3u;
    a[i] &= 0xf0f0f0ffu;
    a[i] >>= 2;
    r += a[i];
  }
  long x = -1234567890L;
  x = x * 1000L - 123L;
  x >>= 3;
  x ^= 0x55aa55aaL;
  unsigned char b = 0x80;
  b >>= 2;
  b ^= 0xff;
  short s = -1234;
  s >>= 2;
  printf("%x %x %x %x\n", a[0], a[1], a[2], a[3]);
  printf("%ld %x %d %d\n", x, r, b, s);
  return (int)((r + x + b + s) & 127);
}
