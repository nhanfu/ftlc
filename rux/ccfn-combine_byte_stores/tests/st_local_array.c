int main(void) {
  unsigned char b[4];
  unsigned x = 0x12345678u;
  b[0] = x; b[1] = x >> 8; b[2] = x >> 16; b[3] = x >> 24;
  return b[0] + b[3];
}
