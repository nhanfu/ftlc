void f(unsigned char *p, unsigned x) {
  unsigned char *q = p + 2;
  p[1] = x >> 8;
  q[0] = x >> 16;
  q[1] = x >> 24;
  p[0] = x;
}
int main(void) { unsigned char b[4]; f(b, 0x12345678u); return b[0] + b[3]; }
