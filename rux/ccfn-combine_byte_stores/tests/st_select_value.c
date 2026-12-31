void f(unsigned char *p, unsigned a, unsigned b, int c) {
  unsigned x = c ? a : b;
  p[0] = x; p[1] = x >> 8; p[2] = x >> 16; p[3] = x >> 24;
}
int main(void) { unsigned char b[4]; f(b, 0x12345678u, 0x9abcdef0u, 0); return b[0] + b[3]; }
