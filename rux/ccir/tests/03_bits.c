unsigned bits(unsigned a, unsigned b) {
  return (a & b) | (a ^ ~b) | (a << 3) | (a >> 5) | (b << (a & 15));
}
int sbits(int a, int b) { return (a & b) ^ (a >> 3) + (-a) + (!b); }
int main(void) { return (int)bits(0x12345678u, 0x9abcdefu) + sbits(-33, 7); }
