void f(unsigned char *p, unsigned x, unsigned y) {
  p[0] = x;
  p[1] = x >> 8;
  p[2] = y;
  p[3] = y >> 8;
}
int main(void) { unsigned char b[4]; f(b, 0x1234u, 0x5678u); return b[0] + b[3]; }
