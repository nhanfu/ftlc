void f(unsigned char *p, unsigned x, unsigned y) {
  p[0] = x;
  unsigned q = x / y;
  p[1] = x >> 8;
  p[2] = q;
  p[3] = q >> 8;
}
int main(void) { unsigned char b[4]; f(b, 0x12345678u, 7u); return b[0] + b[3]; }
