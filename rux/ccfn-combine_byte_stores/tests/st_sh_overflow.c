void f(unsigned char *p, unsigned x) {
  *(unsigned short *)(p + 2) = x >> 16;
  p[0] = x;
  p[1] = x >> 8;
}
int main(void) { unsigned char b[4]; f(b, 0x12345678u); return b[0] + b[1] + b[2] + b[3]; }
