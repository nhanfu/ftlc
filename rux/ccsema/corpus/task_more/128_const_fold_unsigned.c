int main(void) {
  unsigned long a = 0x8000000000000000ul >> 63;
  unsigned long b = 0xfffffffffffffffful / 3;
  unsigned long c = 0xfffffffffffffffful % 7;
  int d = (0xffffffffu > 2u) + (0x8000000000000000ul < 1ul);
  long e = (unsigned long)-1 / 2;
  int f = (1ul << 63) >> 63;
  unsigned long g = 0x8000000000000001ul >> 1;
  return (int)(a + b + c + d + e + f + g);
}
