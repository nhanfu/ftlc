int main(void) {
  unsigned long a = 0x8000000000000000ul >> 1;
  unsigned long b = 0xfedcba9876543210ul >> 32;
  int c = (0xffffffffu > 1u) + (0xfffffffffffffffful > 0ul) * 2 + (1ul < 0x8000000000000000ul) * 4;
  unsigned long d = 0xfffffffffffffffful / 7ul;
  unsigned long e = 0xfffffffffffffffful % 1000ul;
  return (int)((a ^ b ^ d ^ e) & 255) + c;
}
