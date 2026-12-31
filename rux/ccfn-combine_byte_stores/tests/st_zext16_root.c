void f(unsigned char *p, unsigned x) {
  unsigned short h = x;
  p[0] = h;
  p[1] = h >> 8;
  p[2] = x >> 16;
  p[3] = x >> 24;
}
int main(void) { unsigned char b[4]; f(b, 0x12345678u); return b[0] + b[3]; }
