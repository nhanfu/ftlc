void f(unsigned char *p, unsigned x) {
  p[0] = x; p[1] = x >> 8; p[2] = x >> 16; p[3] = x >> 24; p[4] = 7;
}
int main(void) { unsigned char b[5]; f(b, 0x12345678u); return b[0] + b[4]; }
