void f(unsigned char *p, unsigned x) {
  unsigned y = x + 1;
  p[0] = y;
  p[1] = y >> 8;
  p[2] = y >> 16;
  p[3] = y >> 24;
}
int main(void) { unsigned char b[4]; f(b, 0x12345678u); return b[0] + b[3]; }
