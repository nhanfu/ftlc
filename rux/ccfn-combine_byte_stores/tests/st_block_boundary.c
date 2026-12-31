void f(unsigned char *p, unsigned x, int c) {
  p[0] = x;
  if (c) p[1] = 9;
  p[2] = x >> 8;
  p[3] = x >> 16;
}
int main(void) { unsigned char b[4]; f(b, 0x12345678u, 1); return b[0] + b[2] + b[3]; }
