void f(unsigned char *p, unsigned x, unsigned y) {
  p[0] = x;
  p[1] = x >> 8;
  p[2] = x >> 16;
  p[3] = x >> 24;
  p[4] = y;
  p[5] = y >> 8;
  p[6] = y >> 16;
  p[7] = y >> 24;
}
int main(void) { unsigned char b[8]; f(b, 0x12345678u, 0x9abcdef0u); return b[0] + b[7]; }
