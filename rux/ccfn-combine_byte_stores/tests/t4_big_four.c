void f(unsigned char *p, unsigned x) {
  p[0] = x >> 24;
  p[1] = x >> 16;
  p[2] = x >> 8;
  p[3] = x;
}
int main(void) { unsigned char b[4]; f(b, 0x12345678u); return b[0] + b[3]; }
