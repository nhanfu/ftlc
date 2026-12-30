long gx = 1234567890123L;
unsigned long gu = 10000000000000000000ul;
unsigned long gh = 0xfffffffffffffffful;
unsigned long gbig[2] = { 18446744073709551615ul, 0x8000000000000000ul };
int main(void) {
  long x = 1234567890123L;
  unsigned long u = 10000000000000000000ul;
  unsigned long h = 0xfffffffffffffffful;
  unsigned long k = 9223372036854775808ul;
  long n = -9223372036854775807L - 1;
  return (int)((x + (long)u + (long)h + (long)k + (long)gx + (long)gu + (long)gh + (long)gbig[0] + (long)gbig[1] + n) & 255);
}
