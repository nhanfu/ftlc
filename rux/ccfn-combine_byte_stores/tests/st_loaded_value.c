void f(unsigned char *p, unsigned *src) {
  unsigned x = *src;
  p[0] = x; p[1] = x >> 8; p[2] = x >> 16; p[3] = x >> 24;
}
int main(void) { unsigned char b[4]; unsigned s = 0x12345678u; f(b, &s); return b[0] + b[3]; }
